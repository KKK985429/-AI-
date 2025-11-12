#include <omnetpp.h>
#include "pkt_m.h"
#include <vector>
#include <queue>

using namespace omnetpp;

class InterClusterSwitch : public cSimpleModule
{
  protected:
    std::vector<cQueue> outQueues;
    std::vector<cMessage*> sendMsgs;
    int outQueueCapacity = 5000;  // 默认值
    simsignal_t interRoutingDroppedSignal;
    long interDroppedTotal = 0;
    std::vector<long> arrivedPerOut;
    std::vector<long> droppedPerOut;

    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;
    void trySendFromOutput(int outIndex);
};

Define_Module(InterClusterSwitch);

void InterClusterSwitch::initialize()
{
    interRoutingDroppedSignal = registerSignal("interRoutingDroppedPkts");
    emit(interRoutingDroppedSignal, 0);

    int nOut = gateSize("torOut");
    if (nOut <= 0) nOut = 2;
    outQueues.resize(nOut);
    sendMsgs.resize(nOut, nullptr);
    arrivedPerOut.assign(nOut, 0);
    droppedPerOut.assign(nOut, 0);

    if (hasPar("queueCapacity"))
        outQueueCapacity = par("queueCapacity").intValue();

    for (int i = 0; i < nOut; ++i) {
        outQueues[i].setName((std::string("interOutQueue-")+std::to_string(i)).c_str());
        sendMsgs[i] = new cMessage((std::string("interSend-")+std::to_string(i)).c_str());
    }
}

void InterClusterSwitch::handleMessage(cMessage *msg)
{
    for (size_t i = 0; i < sendMsgs.size(); ++i) {
        if (msg == sendMsgs[i]) {
            trySendFromOutput((int)i);
            return;
        }
    }

    pkt *pkt_temp = check_and_cast<pkt*>(msg);
    cGate *arrivalGate = msg->getArrivalGate();
    int arrivalIndex = arrivalGate->getIndex();

    int outIndex = (arrivalIndex == 0) ? 1 : 0;
    if (outIndex < 0 || outIndex >= (int)outQueues.size()) {
        EV_WARN << "InterClusterSwitch: computed invalid outIndex " << outIndex << ", dropping." << endl;
        interDroppedTotal++;
        emit(interRoutingDroppedSignal, 1);
        delete pkt_temp;
        return;
    }

    arrivedPerOut[outIndex]++;

    cGate *outGate = gate("torOut", outIndex);
    if (outQueues[outIndex].isEmpty() && !outGate->getTransmissionChannel()->isBusy()) {
        send(pkt_temp, "torOut", outIndex);
    } else {
        if (outQueues[outIndex].getLength() < outQueueCapacity) {
            outQueues[outIndex].insert(pkt_temp);
            if (!sendMsgs[outIndex]->isScheduled())
                scheduleAt(simTime() + 0.000001, sendMsgs[outIndex]);
        } else {
            droppedPerOut[outIndex]++;
            interDroppedTotal++;
            emit(interRoutingDroppedSignal, 1);
            EV_WARN << "InterClusterSwitch outQueue[" << outIndex << "] full, dropping packet." << endl;
            delete pkt_temp;
        }
    }
}

void InterClusterSwitch::trySendFromOutput(int outIndex)
{
    cGate *outGate = gate("torOut", outIndex);
    if (!outQueues[outIndex].isEmpty() && !outGate->getTransmissionChannel()->isBusy()) {
        pkt *p = check_and_cast<pkt*>(outQueues[outIndex].pop());
        send(p, "torOut", outIndex);
    }
    if (!outQueues[outIndex].isEmpty()) {
        if (!sendMsgs[outIndex]->isScheduled())
            scheduleAt(simTime() + 0.000001, sendMsgs[outIndex]);
    }
}

void InterClusterSwitch::finish()
{
    EV_INFO << "[InterClusterSwitch " << getIndex() << "] interDroppedTotal=" << interDroppedTotal << endl;
    recordScalar("interDroppedTotal", interDroppedTotal);
    long totalArr = 0, totalDrop = 0;
    for (size_t i = 0; i < arrivedPerOut.size(); ++i) {
        totalArr += arrivedPerOut[i];
        totalDrop += droppedPerOut[i];
        recordScalar((std::string("inter_arrived_out_")+std::to_string(i)).c_str(), arrivedPerOut[i]);
        recordScalar((std::string("inter_dropped_out_")+std::to_string(i)).c_str(), droppedPerOut[i]);
    }
    recordScalar("inter_totalArrived", totalArr);
    recordScalar("inter_totalDropped", totalDrop);

    for (auto m : sendMsgs)
        cancelAndDelete(m);
}
