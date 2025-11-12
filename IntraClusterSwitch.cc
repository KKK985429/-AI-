#include <omnetpp.h>
#include "pkt_m.h"
#include <vector>
#include <queue>

using namespace omnetpp;

class IntraClusterSwitch : public cSimpleModule
{
  protected:
    std::vector<cQueue> outQueues;
    std::vector<cMessage*> sendMsgs;
    int outQueueCapacity = 10000;  // 默认值，如果 NED/INI 设置会覆盖
    simsignal_t routingDroppedPktsSignal;
    long routingDroppedTotal = 0;
    std::vector<long> arrivedPerOut;
    std::vector<long> droppedPerOut;

    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;

    void trySendFromOutput(int outIndex);
};

Define_Module(IntraClusterSwitch);

void IntraClusterSwitch::initialize()
{
    routingDroppedPktsSignal = registerSignal("routingDroppedPkts");
    emit(routingDroppedPktsSignal, 0);

    int nOut = gateSize("torOut");
    if (nOut <= 0)
        throw cRuntimeError("IntraClusterSwitch: torOut gateSize() must be > 0");

    outQueues.resize(nOut);
    sendMsgs.resize(nOut, nullptr);
    arrivedPerOut.assign(nOut, 0);
    droppedPerOut.assign(nOut, 0);

    // 使用 NED/INI 的 queueCapacity 参数
    if (hasPar("queueCapacity"))
        outQueueCapacity = par("queueCapacity").intValue();

    // name each queue and create self-messages
    for (int i = 0; i < nOut; ++i) {
        outQueues[i].setName((std::string("outQueue-")+std::to_string(i)).c_str());
        sendMsgs[i] = new cMessage((std::string("sendOut-")+std::to_string(i)).c_str());
    }
}

void IntraClusterSwitch::handleMessage(cMessage *msg)
{
    for (size_t i = 0; i < sendMsgs.size(); ++i) {
        if (msg == sendMsgs[i]) {
            trySendFromOutput((int)i);
            return;
        }
    }

    pkt *pkt_temp = check_and_cast<pkt*>(msg);
    int dstTorIndex = pkt_temp->getDst_ToR();
    int myIndex = getIndex();

    int dstCluster = dstTorIndex / 8;
    if (myIndex != dstCluster) {
        EV_WARN << "IntraSwitch[" << myIndex << "] rcvd pkt for wrong cluster: "
                << dstCluster << ", dropping." << endl;
        emit(routingDroppedPktsSignal, 1);
        routingDroppedTotal++;
        delete pkt_temp;
        return;
    }

    int outputGateIndex = dstTorIndex % gateSize("torOut");
    if (outputGateIndex < 0 || outputGateIndex >= (int)outQueues.size()) {
        EV_WARN << "IntraClusterSwitch " << myIndex
                << " output gate index " << outputGateIndex
                << " invalid, dropping packet." << endl;
        emit(routingDroppedPktsSignal, 1);
        routingDroppedTotal++;
        delete pkt_temp;
        return;
    }

    arrivedPerOut[outputGateIndex]++;

    cGate *outGate = gate("torOut", outputGateIndex);
    if (outQueues[outputGateIndex].isEmpty() && !outGate->getTransmissionChannel()->isBusy()) {
        send(pkt_temp, "torOut", outputGateIndex);
    } else {
        if (outQueues[outputGateIndex].getLength() < outQueueCapacity) {
            outQueues[outputGateIndex].insert(pkt_temp);
            if (!sendMsgs[outputGateIndex]->isScheduled())
                scheduleAt(simTime() + 0.000001, sendMsgs[outputGateIndex]);
        } else {
            droppedPerOut[outputGateIndex]++;
            emit(routingDroppedPktsSignal, 1);
            routingDroppedTotal++;
            EV_WARN << "IntraClusterSwitch outQueue[" << outputGateIndex << "] full, dropping packet." << endl;
            delete pkt_temp;
        }
    }
}

void IntraClusterSwitch::trySendFromOutput(int outIndex)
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

void IntraClusterSwitch::finish()
{
    EV_INFO << "[IntraClusterSwitch " << getIndex()
            << "] routingDroppedTotal=" << routingDroppedTotal << endl;

    recordScalar("routingDroppedTotal", routingDroppedTotal);
    long totalArr = 0, totalDrop = 0;
    for (size_t i = 0; i < arrivedPerOut.size(); ++i) {
        totalArr += arrivedPerOut[i];
        totalDrop += droppedPerOut[i];
        recordScalar((std::string("arrived_out_")+std::to_string(i)).c_str(), arrivedPerOut[i]);
        recordScalar((std::string("dropped_out_")+std::to_string(i)).c_str(), droppedPerOut[i]);
    }
    recordScalar("totalArrived", totalArr);
    recordScalar("totalDropped", totalDrop);

    for (auto m : sendMsgs)
        cancelAndDelete(m);
}
