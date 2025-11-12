// FlowMsg.msg
// 描述一个通信流（Flow）的元信息。
packet FlowMsg
{
    int srcCardId;
    int dstCardId;
    long flowSize;
}