//
// pkt.msg
// 网络里传输的单个数据包
packet pkt
{
    int src_card_index;     // 源 GPU 卡索引
    int dst_card_index;     // 目的 GPU 卡索引
    int pkt_size @unit(B);  // 数据包大小
    int flow_size;          // 原始流大小
    int src_ToR;            // 源 ToR 索引
    int dst_ToR;            // 目的 ToR 索引
    int hopCount = 0;       // 跳数，默认为0
    simtime_t creationTime; // 数据包创建时间
}
