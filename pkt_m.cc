//
// Generated file, do not edit! Created by opp_msgtool 6.1 from src/pkt.msg.
//

// Disable warnings about unused variables, empty switch stmts, etc:
#ifdef _MSC_VER
#  pragma warning(disable:4101)
#  pragma warning(disable:4065)
#endif

#if defined(__clang__)
#  pragma clang diagnostic ignored "-Wshadow"
#  pragma clang diagnostic ignored "-Wconversion"
#  pragma clang diagnostic ignored "-Wunused-parameter"
#  pragma clang diagnostic ignored "-Wc++98-compat"
#  pragma clang diagnostic ignored "-Wunreachable-code-break"
#  pragma clang diagnostic ignored "-Wold-style-cast"
#elif defined(__GNUC__)
#  pragma GCC diagnostic ignored "-Wshadow"
#  pragma GCC diagnostic ignored "-Wconversion"
#  pragma GCC diagnostic ignored "-Wunused-parameter"
#  pragma GCC diagnostic ignored "-Wold-style-cast"
#  pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#  pragma GCC diagnostic ignored "-Wfloat-conversion"
#endif

#include <iostream>
#include <sstream>
#include <memory>
#include <type_traits>
#include "pkt_m.h"

namespace omnetpp {

// Template pack/unpack rules. They are declared *after* a1l type-specific pack functions for multiple reasons.
// They are in the omnetpp namespace, to allow them to be found by argument-dependent lookup via the cCommBuffer argument

// Packing/unpacking an std::vector
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::vector<T,A>& v)
{
    int n = v.size();
    doParsimPacking(buffer, n);
    for (int i = 0; i < n; i++)
        doParsimPacking(buffer, v[i]);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::vector<T,A>& v)
{
    int n;
    doParsimUnpacking(buffer, n);
    v.resize(n);
    for (int i = 0; i < n; i++)
        doParsimUnpacking(buffer, v[i]);
}

// Packing/unpacking an std::list
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::list<T,A>& l)
{
    doParsimPacking(buffer, (int)l.size());
    for (typename std::list<T,A>::const_iterator it = l.begin(); it != l.end(); ++it)
        doParsimPacking(buffer, (T&)*it);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::list<T,A>& l)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        l.push_back(T());
        doParsimUnpacking(buffer, l.back());
    }
}

// Packing/unpacking an std::set
template<typename T, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::set<T,Tr,A>& s)
{
    doParsimPacking(buffer, (int)s.size());
    for (typename std::set<T,Tr,A>::const_iterator it = s.begin(); it != s.end(); ++it)
        doParsimPacking(buffer, *it);
}

template<typename T, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::set<T,Tr,A>& s)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        T x;
        doParsimUnpacking(buffer, x);
        s.insert(x);
    }
}

// Packing/unpacking an std::map
template<typename K, typename V, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::map<K,V,Tr,A>& m)
{
    doParsimPacking(buffer, (int)m.size());
    for (typename std::map<K,V,Tr,A>::const_iterator it = m.begin(); it != m.end(); ++it) {
        doParsimPacking(buffer, it->first);
        doParsimPacking(buffer, it->second);
    }
}

template<typename K, typename V, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::map<K,V,Tr,A>& m)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        K k; V v;
        doParsimUnpacking(buffer, k);
        doParsimUnpacking(buffer, v);
        m[k] = v;
    }
}

// Default pack/unpack function for arrays
template<typename T>
void doParsimArrayPacking(omnetpp::cCommBuffer *b, const T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimPacking(b, t[i]);
}

template<typename T>
void doParsimArrayUnpacking(omnetpp::cCommBuffer *b, T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimUnpacking(b, t[i]);
}

// Default rule to prevent compiler from choosing base class' doParsimPacking() function
template<typename T>
void doParsimPacking(omnetpp::cCommBuffer *, const T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimPacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

template<typename T>
void doParsimUnpacking(omnetpp::cCommBuffer *, T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimUnpacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

}  // namespace omnetpp

Register_Class(pkt)

pkt::pkt(const char *name, short kind) : ::omnetpp::cPacket(name, kind)
{
}

pkt::pkt(const pkt& other) : ::omnetpp::cPacket(other)
{
    copy(other);
}

pkt::~pkt()
{
}

pkt& pkt::operator=(const pkt& other)
{
    if (this == &other) return *this;
    ::omnetpp::cPacket::operator=(other);
    copy(other);
    return *this;
}

void pkt::copy(const pkt& other)
{
    this->src_card_index = other.src_card_index;
    this->dst_card_index = other.dst_card_index;
    this->pkt_size = other.pkt_size;
    this->flow_size = other.flow_size;
    this->src_ToR = other.src_ToR;
    this->dst_ToR = other.dst_ToR;
    this->hopCount = other.hopCount;
    this->creationTime = other.creationTime;
}

void pkt::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::omnetpp::cPacket::parsimPack(b);
    doParsimPacking(b,this->src_card_index);
    doParsimPacking(b,this->dst_card_index);
    doParsimPacking(b,this->pkt_size);
    doParsimPacking(b,this->flow_size);
    doParsimPacking(b,this->src_ToR);
    doParsimPacking(b,this->dst_ToR);
    doParsimPacking(b,this->hopCount);
    doParsimPacking(b,this->creationTime);
}

void pkt::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::omnetpp::cPacket::parsimUnpack(b);
    doParsimUnpacking(b,this->src_card_index);
    doParsimUnpacking(b,this->dst_card_index);
    doParsimUnpacking(b,this->pkt_size);
    doParsimUnpacking(b,this->flow_size);
    doParsimUnpacking(b,this->src_ToR);
    doParsimUnpacking(b,this->dst_ToR);
    doParsimUnpacking(b,this->hopCount);
    doParsimUnpacking(b,this->creationTime);
}

int pkt::getSrc_card_index() const
{
    return this->src_card_index;
}

void pkt::setSrc_card_index(int src_card_index)
{
    this->src_card_index = src_card_index;
}

int pkt::getDst_card_index() const
{
    return this->dst_card_index;
}

void pkt::setDst_card_index(int dst_card_index)
{
    this->dst_card_index = dst_card_index;
}

int pkt::getPkt_size() const
{
    return this->pkt_size;
}

void pkt::setPkt_size(int pkt_size)
{
    this->pkt_size = pkt_size;
}

int pkt::getFlow_size() const
{
    return this->flow_size;
}

void pkt::setFlow_size(int flow_size)
{
    this->flow_size = flow_size;
}

int pkt::getSrc_ToR() const
{
    return this->src_ToR;
}

void pkt::setSrc_ToR(int src_ToR)
{
    this->src_ToR = src_ToR;
}

int pkt::getDst_ToR() const
{
    return this->dst_ToR;
}

void pkt::setDst_ToR(int dst_ToR)
{
    this->dst_ToR = dst_ToR;
}

int pkt::getHopCount() const
{
    return this->hopCount;
}

void pkt::setHopCount(int hopCount)
{
    this->hopCount = hopCount;
}

omnetpp::simtime_t pkt::getCreationTime() const
{
    return this->creationTime;
}

void pkt::setCreationTime(omnetpp::simtime_t creationTime)
{
    this->creationTime = creationTime;
}

class pktDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_src_card_index,
        FIELD_dst_card_index,
        FIELD_pkt_size,
        FIELD_flow_size,
        FIELD_src_ToR,
        FIELD_dst_ToR,
        FIELD_hopCount,
        FIELD_creationTime,
    };
  public:
    pktDescriptor();
    virtual ~pktDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(pktDescriptor)

pktDescriptor::pktDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(pkt)), "omnetpp::cPacket")
{
    propertyNames = nullptr;
}

pktDescriptor::~pktDescriptor()
{
    delete[] propertyNames;
}

bool pktDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<pkt *>(obj)!=nullptr;
}

const char **pktDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *pktDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int pktDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 8+base->getFieldCount() : 8;
}

unsigned int pktDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_src_card_index
        FD_ISEDITABLE,    // FIELD_dst_card_index
        FD_ISEDITABLE,    // FIELD_pkt_size
        FD_ISEDITABLE,    // FIELD_flow_size
        FD_ISEDITABLE,    // FIELD_src_ToR
        FD_ISEDITABLE,    // FIELD_dst_ToR
        FD_ISEDITABLE,    // FIELD_hopCount
        FD_ISEDITABLE,    // FIELD_creationTime
    };
    return (field >= 0 && field < 8) ? fieldTypeFlags[field] : 0;
}

const char *pktDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "src_card_index",
        "dst_card_index",
        "pkt_size",
        "flow_size",
        "src_ToR",
        "dst_ToR",
        "hopCount",
        "creationTime",
    };
    return (field >= 0 && field < 8) ? fieldNames[field] : nullptr;
}

int pktDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "src_card_index") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "dst_card_index") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "pkt_size") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "flow_size") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "src_ToR") == 0) return baseIndex + 4;
    if (strcmp(fieldName, "dst_ToR") == 0) return baseIndex + 5;
    if (strcmp(fieldName, "hopCount") == 0) return baseIndex + 6;
    if (strcmp(fieldName, "creationTime") == 0) return baseIndex + 7;
    return base ? base->findField(fieldName) : -1;
}

const char *pktDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_src_card_index
        "int",    // FIELD_dst_card_index
        "int",    // FIELD_pkt_size
        "int",    // FIELD_flow_size
        "int",    // FIELD_src_ToR
        "int",    // FIELD_dst_ToR
        "int",    // FIELD_hopCount
        "omnetpp::simtime_t",    // FIELD_creationTime
    };
    return (field >= 0 && field < 8) ? fieldTypeStrings[field] : nullptr;
}

const char **pktDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        case FIELD_pkt_size: {
            static const char *names[] = { "unit",  nullptr };
            return names;
        }
        default: return nullptr;
    }
}

const char *pktDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        case FIELD_pkt_size:
            if (!strcmp(propertyName, "unit")) return "B";
            return nullptr;
        default: return nullptr;
    }
}

int pktDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    pkt *pp = omnetpp::fromAnyPtr<pkt>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void pktDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    pkt *pp = omnetpp::fromAnyPtr<pkt>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'pkt'", field);
    }
}

const char *pktDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    pkt *pp = omnetpp::fromAnyPtr<pkt>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string pktDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    pkt *pp = omnetpp::fromAnyPtr<pkt>(object); (void)pp;
    switch (field) {
        case FIELD_src_card_index: return long2string(pp->getSrc_card_index());
        case FIELD_dst_card_index: return long2string(pp->getDst_card_index());
        case FIELD_pkt_size: return long2string(pp->getPkt_size());
        case FIELD_flow_size: return long2string(pp->getFlow_size());
        case FIELD_src_ToR: return long2string(pp->getSrc_ToR());
        case FIELD_dst_ToR: return long2string(pp->getDst_ToR());
        case FIELD_hopCount: return long2string(pp->getHopCount());
        case FIELD_creationTime: return simtime2string(pp->getCreationTime());
        default: return "";
    }
}

void pktDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    pkt *pp = omnetpp::fromAnyPtr<pkt>(object); (void)pp;
    switch (field) {
        case FIELD_src_card_index: pp->setSrc_card_index(string2long(value)); break;
        case FIELD_dst_card_index: pp->setDst_card_index(string2long(value)); break;
        case FIELD_pkt_size: pp->setPkt_size(string2long(value)); break;
        case FIELD_flow_size: pp->setFlow_size(string2long(value)); break;
        case FIELD_src_ToR: pp->setSrc_ToR(string2long(value)); break;
        case FIELD_dst_ToR: pp->setDst_ToR(string2long(value)); break;
        case FIELD_hopCount: pp->setHopCount(string2long(value)); break;
        case FIELD_creationTime: pp->setCreationTime(string2simtime(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'pkt'", field);
    }
}

omnetpp::cValue pktDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    pkt *pp = omnetpp::fromAnyPtr<pkt>(object); (void)pp;
    switch (field) {
        case FIELD_src_card_index: return pp->getSrc_card_index();
        case FIELD_dst_card_index: return pp->getDst_card_index();
        case FIELD_pkt_size: return pp->getPkt_size();
        case FIELD_flow_size: return pp->getFlow_size();
        case FIELD_src_ToR: return pp->getSrc_ToR();
        case FIELD_dst_ToR: return pp->getDst_ToR();
        case FIELD_hopCount: return pp->getHopCount();
        case FIELD_creationTime: return pp->getCreationTime().dbl();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'pkt' as cValue -- field index out of range?", field);
    }
}

void pktDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    pkt *pp = omnetpp::fromAnyPtr<pkt>(object); (void)pp;
    switch (field) {
        case FIELD_src_card_index: pp->setSrc_card_index(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_dst_card_index: pp->setDst_card_index(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_pkt_size: pp->setPkt_size(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_flow_size: pp->setFlow_size(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_src_ToR: pp->setSrc_ToR(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_dst_ToR: pp->setDst_ToR(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_hopCount: pp->setHopCount(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_creationTime: pp->setCreationTime(value.doubleValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'pkt'", field);
    }
}

const char *pktDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr pktDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    pkt *pp = omnetpp::fromAnyPtr<pkt>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void pktDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    pkt *pp = omnetpp::fromAnyPtr<pkt>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'pkt'", field);
    }
}

namespace omnetpp {

}  // namespace omnetpp

