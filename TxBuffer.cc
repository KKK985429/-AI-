#include <omnetpp.h>
#include "pkt_m.h"
#include <iomanip> // 🔹 格式化输出百分比

using namespace omnetpp;

class TxBuffer : public cSimpleModule
{
  private:
    cQueue intraQueue;
    cQueue interQueue;

    cMessage *sendIntraMsg;
    cMessage *sendInterMsg;

    simsignal_t intraQueueSizeSignal;
    simsignal_t interQueueSizeSignal;
    simsignal_t intraDroppedPktsSignal;
    simsignal_t interDroppedPktsSignal;

    int intraQueueCapacity;
    int interQueueCapacity;

    long intraDroppedTotal = 0;
    long interDroppedTotal = 0;

    long totalIntraArrived = 0;
    long totalInterArrived = 0;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void refreshDisplay() const override;
    void sendFromQueue(cQueue &queue, cMessage *selfMsg, const char *outGate, const char *creditGateName);

    virtual void finish() override;

  public:
    virtual ~TxBuffer();
};

Define_Module(TxBuffer);

TxBuffer::~TxBuffer()
{
    cancelAndDelete(sendIntraMsg);
    cancelAndDelete(sendInterMsg);
}

void TxBuffer::initialize()
{
    intraQueue.setName("intraQueue");
    interQueue.setName("interQueue");

    intraQueueSizeSignal = registerSignal("intraQueueSize");
    interQueueSizeSignal = registerSignal("interQueueSize");
    intraDroppedPktsSignal = registerSignal("intraDroppedPkts");
    interDroppedPktsSignal = registerSignal("interDroppedPkts");

    emit(intraQueueSizeSignal, intraQueue.getLength());
    emit(interQueueSizeSignal, interQueue.getLength());
    emit(intraDroppedPktsSignal, 0);
    emit(interDroppedPktsSignal, 0);

    intraQueueCapacity = par("intraQueueCapacity");
    interQueueCapacity = par("interQueueCapacity");

    if (!hasGate("outIntra") || !hasGate("outInter"))
        throw cRuntimeError("TxBuffer: output gates not properly configured");

    if (!hasGate("creditOutIntra") || !hasGate("creditOutInter"))
        throw cRuntimeError("TxBuffer: Credit output gates not properly configured");

    sendIntraMsg = new cMessage("sendIntraMsg");
    sendInterMsg = new cMessage("sendInterMsg");
}

void TxBuffer::sendFromQueue(cQueue &queue, cMessage *selfMsg, const char *outGate, const char *creditGateName)
{
    if (!queue.isEmpty() && !gate(outGate)->getTransmissionChannel()->isBusy()) {
        pkt *pktToSend = check_and_cast<pkt*>(queue.pop());
        send(pktToSend, outGate);
        send(new cMessage("credit"), creditGateName);
    }

    if (!queue.isEmpty() && !selfMsg->isScheduled())
        scheduleAt(simTime() + 0.001, selfMsg);
}

void TxBuffer::handleMessage(cMessage *msg)
{
    if (msg == sendIntraMsg) {
        sendFromQueue(intraQueue, sendIntraMsg, "outIntra", "creditOutIntra");
    }
    else if (msg == sendInterMsg) {
        sendFromQueue(interQueue, sendInterMsg, "outInter", "creditOutInter");
    }
    else {
        // --- 🔹 Intra traffic ---
        if (msg->arrivedOn("inIntra")) {
            totalIntraArrived++;

            if (intraQueue.isEmpty() && !gate("outIntra")->getTransmissionChannel()->isBusy()) {
                send(msg, "outIntra");
                send(new cMessage("credit"), "creditOutIntra");
            } else if (intraQueue.getLength() < intraQueueCapacity) {
                // 🔹 队列未满 -> 入队
                intraQueue.insert(msg);
            } else {
                // 🔹 队列满 -> 丢包
                intraDroppedTotal++;
                emit(intraDroppedPktsSignal, 1);
                delete msg;
            }
        }

        // --- 🔹 Inter traffic ---
        else if (msg->arrivedOn("inInter")) {
            totalInterArrived++;

            if (interQueue.isEmpty() && !gate("outInter")->getTransmissionChannel()->isBusy()) {
                send(msg, "outInter");
                send(new cMessage("credit"), "creditOutInter");
            } else if (interQueue.getLength() < interQueueCapacity) {
                interQueue.insert(msg);
            } else {
                interDroppedTotal++;
                emit(interDroppedPktsSignal, 1);
                delete msg;
            }
        }

        if (intraQueue.getLength() > 0 && !sendIntraMsg->isScheduled()) {
            scheduleAt(simTime() + 0.001, sendIntraMsg);
        }
        if (interQueue.getLength() > 0 && !sendInterMsg->isScheduled()) {
            scheduleAt(simTime() + 0.001, sendInterMsg);
        }
    }

    emit(intraQueueSizeSignal, intraQueue.getLength());
    emit(interQueueSizeSignal, interQueue.getLength());
}


void TxBuffer::refreshDisplay() const
{
    char buf[80];
    sprintf(buf, "intra: %ld/%d\ninter: %ld/%d",
            (long)intraQueue.getLength(), intraQueueCapacity,
            (long)interQueue.getLength(), interQueueCapacity);
    getDisplayString().setTagArg("t", 0, buf);
}

void TxBuffer::finish()
{
    // 1. 计算丢包率
    double intraDropRate = (totalIntraArrived == 0) ? 0.0 : (double)intraDroppedTotal / totalIntraArrived;
    double interDropRate = (totalInterArrived == 0) ? 0.0 : (double)interDroppedTotal / totalInterArrived;

    // 2. 输出统计
    EV_INFO << "[TXB " << getParentModule()->getIndex() << "] Intra Queue Stats: "
            << "Arrived=" << totalIntraArrived
            << ", Dropped=" << intraDroppedTotal
            << ", Drop Rate=" << std::fixed << std::setprecision(4) << intraDropRate * 100 << "%" << endl;

    EV_INFO << "[TXB " << getParentModule()->getIndex() << "] Inter Queue Stats: "
            << "Arrived=" << totalInterArrived
            << ", Dropped=" << interDroppedTotal
            << ", Drop Rate=" << std::fixed << std::setprecision(4) << interDropRate * 100 << "%" << endl;

    // 3. 输出到 scalar 文件
    recordScalar("totalIntraArrived", totalIntraArrived);
    recordScalar("intraDroppedTotal", intraDroppedTotal);
    recordScalar("intraDropRate", intraDropRate);

    recordScalar("totalInterArrived", totalInterArrived);
    recordScalar("interDroppedTotal", interDroppedTotal);
    recordScalar("interDropRate", interDropRate);
}
