#include <omnetpp.h>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include "FlowMsg_m.h"
#include "pkt_m.h"

using namespace omnetpp;

struct Flow {
    int src;
    int dst;
    long flowSize;
};

class Card : public cSimpleModule
{
  private:
    // 🔹 静态全局缓存（所有 Card 共用一次）
    static bool dataLoaded;
    static std::vector<Flow> allFlows;

    std::vector<Flow> myFlows;
    cMessage *sendEvent = nullptr;
    long numSentFlows = 0;
    long numReceivedPackets = 0;
    size_t nextFlowIndex = 0;
    int myCardId = 0;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    void scheduleNextFlow();
    virtual void finish() override;
    void loadFlowsFromFile(const std::string &filePath);
};

bool Card::dataLoaded = false;
std::vector<Flow> Card::allFlows;

Define_Module(Card);

void Card::initialize()
{
    myCardId = getIndex();

    // 第一个 Card 读文件并缓存
    if (!dataLoaded) {
        EV << "Card[0] loading flow file..." << endl;
        loadFlowsFromFile("p2p_out.txt");
        dataLoaded = true;
        EV << "All flows loaded (" << allFlows.size() << " total)." << endl;
    }

    // 每张卡只提取属于自己的流
    for (auto &f : allFlows) {
        if (f.src == myCardId)
            myFlows.push_back(f);
    }
    EV << "Card[" << myCardId << "] has " << myFlows.size() << " flows." << endl;

    sendEvent = new cMessage("sendEvent");
    simtime_t initialDelay = 0.1 + uniform(0, 0.01);
    scheduleAt(simTime() + initialDelay, sendEvent);
}

void Card::loadFlowsFromFile(const std::string &filePath)
{
    std::ifstream inputFile(filePath);
    if (!inputFile.is_open())
        throw cRuntimeError("Cannot open %s", filePath.c_str());

    std::string line;
    while (std::getline(inputFile, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::stringstream ss(line);
        Flow f;
        ss >> f.src >> f.dst >> f.flowSize;
        allFlows.push_back(f);
    }
    inputFile.close();
}

void Card::handleMessage(cMessage *msg)
{
    if (msg == sendEvent) {
        scheduleNextFlow();
    }
    else if (pkt *arrivedPkt = dynamic_cast<pkt*>(msg)) {
        numReceivedPackets++;
        delete arrivedPkt;
    } else {
        EV_WARN << "Card " << myCardId << " got unexpected msg: " << msg->getName() << endl;
        delete msg;
    }
}

void Card::scheduleNextFlow()
{
    if (nextFlowIndex >= myFlows.size()) {
        cancelAndDelete(sendEvent);
        sendEvent = nullptr;
        return;
    }

    Flow &flow = myFlows[nextFlowIndex];
    FlowMsg *flowMsg = new FlowMsg("flowMsg");
    flowMsg->setSrcCardId(flow.src);
    flowMsg->setDstCardId(flow.dst);
    flowMsg->setFlowSize(flow.flowSize);
    send(flowMsg, "out");

    numSentFlows++;
    nextFlowIndex++;

    simtime_t nextTime = simTime() + 0.001 + uniform(0, 0.001);
    scheduleAt(nextTime, sendEvent);
}

void Card::finish()
{
    recordScalar("sent_flows", numSentFlows);
    recordScalar("received_packets", numReceivedPackets);
}
