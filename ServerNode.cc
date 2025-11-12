#include <omnetpp.h>
#include "FlowMsg_m.h"
#include "pkt_m.h"

using namespace omnetpp;

class ServerNode : public cSimpleModule
{
  private:
    int cardsPerServer = 8;
    long numUpFlowSent = 0;
    long numDownPktForwarded = 0;

  protected:
    virtual void initialize() override {
        if (gateSize("cardOut") != cardsPerServer)
            throw cRuntimeError("ServerNode %d gateSize(cardOut) != cardsPerServer", getIndex());
    }

    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override {
        EV << "ServerNode " << getIndex() << " sent " << numUpFlowSent
           << " up Flows and forwarded " << numDownPktForwarded
           << " down packets." << endl;
        recordScalar("upFlowsSent", numUpFlowSent);
        recordScalar("downPktsForwarded", numDownPktForwarded);
    }
};

Define_Module(ServerNode);

void ServerNode::handleMessage(cMessage *msg)
{
    // 上行 FlowMsg
    // 上行（来自 Card/GPU）：接收 FlowMsg，把流元信息（哪个 GPU 要发什么流）上发到 ToR（上游交换/路由模块）
    if (FlowMsg *flowMsg = dynamic_cast<FlowMsg*>(msg)) {
        EV << "ServerNode " << getIndex() << " received FlowMsg from Card "
           << flowMsg->getSrcCardId() << ", forwarding to ToR." << endl;
        send(msg, "toTorOut");
        numUpFlowSent++;
        return;
    }

    // 下行 pkt
    // 下行：接收 pkt，根据 pkt->dst_card_index 判断目标是哪张卡，把包转发到本机对应的 cardOut[index]；
    // 如果包不是发往本机所在的 Server，则当前实现选择丢弃（并 log 警告）
    if (pkt *pktMsg = dynamic_cast<pkt*>(msg)) {
        int dstCardGlobalIndex = pktMsg->getDst_card_index();
        int myServerId = getIndex();
        int dstServerId = dstCardGlobalIndex / cardsPerServer;

        if (myServerId == dstServerId) {
            int localCardIndex = dstCardGlobalIndex % cardsPerServer;
            EV << "ServerNode " << getIndex() << " forwarding pkt to local Card "
               << localCardIndex << endl;
            send(pktMsg, "cardOut", localCardIndex);
            numDownPktForwarded++;
        } else {
            EV_WARN << "ServerNode " << getIndex()
                    << " received pkt for Server " << dstServerId
                    << " (Card " << dstCardGlobalIndex << "), discarding." << endl;
            delete pktMsg;
        }
        return;
    }

    // 未知消息
    EV_WARN << "ServerNode " << getIndex() << " received unknown message: " << msg->getName() << endl;
    delete msg;
}
