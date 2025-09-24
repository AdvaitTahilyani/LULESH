#ifndef _DECL_lulesh_H_
#define _DECL_lulesh_H_
#include "charm++.h"
#include "envelope.h"
#include <memory>
#include "sdag.h"
/* DECLS: readonly CProxy_Main mainProxy;
 */

/* DECLS: readonly CProxy_LuleshChare luleshArray;
 */

/* DECLS: readonly int numElements;
 */

/* DECLS: readonly int nx;
 */

/* DECLS: readonly int tp;
 */

/* DECLS: readonly int numReg;
 */

/* DECLS: readonly int balance;
 */

/* DECLS: readonly int cost;
 */

/* DECLS: readonly int its;
 */

/* DECLS: readonly int quiet;
 */

/* DECLS: readonly int showProg;
 */

/* DECLS: readonly int viz;
 */

/* DECLS: readonly int numFiles;
 */

/* DECLS: readonly double stoptime;
 */

/* DECLS: readonly double dtfixed;
 */

#ifndef GROUPDEPNUM_DECLARED
# define GROUPDEPNUM_DECLARED
struct GroupDepNum
{
  int groupDepNum;
  explicit GroupDepNum(int g = 0) : groupDepNum{g} { }
  operator int() const { return groupDepNum; }
};
#endif
/* DECLS: message BoundaryMsg{
int msgType;
int faceId;
int numFields;
int dataSize;
double data[];
}
;
 */
class BoundaryMsg;
class CMessage_BoundaryMsg:public CkMessage{
  public:
    static int __idx;
    void* operator new(size_t, void*p) { return p; }
    void* operator new(size_t);
    void* operator new(size_t, int*, const int);
    void* operator new(size_t, int*, const int, const GroupDepNum);
    void* operator new(size_t, int*);
#if CMK_MULTIPLE_DELETE
    void operator delete(void*p, void*){dealloc(p);}
    void operator delete(void*p){dealloc(p);}
    void operator delete(void*p, int*, const int){dealloc(p);}
    void operator delete(void*p, int*, const int, const GroupDepNum){dealloc(p);}
    void operator delete(void*p, int*){dealloc(p);}
#endif
    void operator delete(void*p, size_t){dealloc(p);}
    static void* alloc(int,size_t, int*, int, GroupDepNum);
    static void dealloc(void *p);
    CMessage_BoundaryMsg();
    static void *pack(BoundaryMsg *p);
    static BoundaryMsg* unpack(void* p);
    void *operator new(size_t, int);
    void *operator new(size_t, int, const int);
    void *operator new(size_t, int, const int, const GroupDepNum);
#if CMK_MULTIPLE_DELETE
    void operator delete(void *p, int){dealloc(p);}
    void operator delete(void *p, int, const int){dealloc(p);}
    void operator delete(void *p, int, const int, const GroupDepNum){dealloc(p);}
#endif
    static void __register(const char *s, size_t size, CkPackFnPtr pack, CkUnpackFnPtr unpack) {
      __idx = CkRegisterMsg(s, pack, unpack, dealloc, size);
    }
};

#ifndef GROUPDEPNUM_DECLARED
# define GROUPDEPNUM_DECLARED
struct GroupDepNum
{
  int groupDepNum;
  explicit GroupDepNum(int g = 0) : groupDepNum{g} { }
  operator int() const { return groupDepNum; }
};
#endif
/* DECLS: message ReductionMsg{
double dtcourant;
double dthydro;
double gnewdt;
int elemId;
}
;
 */
class ReductionMsg;
class CMessage_ReductionMsg:public CkMessage{
  public:
    static int __idx;
    void* operator new(size_t, void*p) { return p; }
    void* operator new(size_t);
    void* operator new(size_t, int*, const int);
    void* operator new(size_t, int*, const int, const GroupDepNum);
    void* operator new(size_t, int*);
#if CMK_MULTIPLE_DELETE
    void operator delete(void*p, void*){dealloc(p);}
    void operator delete(void*p){dealloc(p);}
    void operator delete(void*p, int*, const int){dealloc(p);}
    void operator delete(void*p, int*, const int, const GroupDepNum){dealloc(p);}
    void operator delete(void*p, int*){dealloc(p);}
#endif
    void operator delete(void*p, size_t){dealloc(p);}
    static void* alloc(int,size_t, int*, int, GroupDepNum);
    static void dealloc(void *p);
    CMessage_ReductionMsg();
    static void *pack(ReductionMsg *p);
    static ReductionMsg* unpack(void* p);
    void *operator new(size_t, const int);
    void *operator new(size_t, const int, const GroupDepNum);
#if CMK_MULTIPLE_DELETE
    void operator delete(void *p, const int){dealloc(p);}
    void operator delete(void *p, const int, const GroupDepNum){dealloc(p);}
#endif
    static void __register(const char *s, size_t size, CkPackFnPtr pack, CkUnpackFnPtr unpack) {
      __idx = CkRegisterMsg(s, pack, unpack, dealloc, size);
    }
};

#ifndef GROUPDEPNUM_DECLARED
# define GROUPDEPNUM_DECLARED
struct GroupDepNum
{
  int groupDepNum;
  explicit GroupDepNum(int g = 0) : groupDepNum{g} { }
  operator int() const { return groupDepNum; }
};
#endif
/* DECLS: message InitMsg{
double einit;
}
;
 */
class InitMsg;
class CMessage_InitMsg:public CkMessage{
  public:
    static int __idx;
    void* operator new(size_t, void*p) { return p; }
    void* operator new(size_t);
    void* operator new(size_t, int*, const int);
    void* operator new(size_t, int*, const int, const GroupDepNum);
    void* operator new(size_t, int*);
#if CMK_MULTIPLE_DELETE
    void operator delete(void*p, void*){dealloc(p);}
    void operator delete(void*p){dealloc(p);}
    void operator delete(void*p, int*, const int){dealloc(p);}
    void operator delete(void*p, int*, const int, const GroupDepNum){dealloc(p);}
    void operator delete(void*p, int*){dealloc(p);}
#endif
    void operator delete(void*p, size_t){dealloc(p);}
    static void* alloc(int,size_t, int*, int, GroupDepNum);
    static void dealloc(void *p);
    CMessage_InitMsg();
    static void *pack(InitMsg *p);
    static InitMsg* unpack(void* p);
    void *operator new(size_t, const int);
    void *operator new(size_t, const int, const GroupDepNum);
#if CMK_MULTIPLE_DELETE
    void operator delete(void *p, const int){dealloc(p);}
    void operator delete(void *p, const int, const GroupDepNum){dealloc(p);}
#endif
    static void __register(const char *s, size_t size, CkPackFnPtr pack, CkUnpackFnPtr unpack) {
      __idx = CkRegisterMsg(s, pack, unpack, dealloc, size);
    }
};

/* DECLS: mainchare Main: Chare{
Main(CkArgMsg* impl_msg);
void timeStepComplete();
void reductionComplete(CkReductionMsg* impl_msg);
void allDone();
};
 */
 class Main;
 class CkIndex_Main;
 class CProxy_Main;
/* --------------- index object ------------------ */
class CkIndex_Main:public CkIndex_Chare{
  public:
    typedef Main local_t;
    typedef CkIndex_Main index_t;
    typedef CProxy_Main proxy_t;
    typedef CProxy_Main element_t;

    static int __idx;
    static void __register(const char *s, size_t size);
    /* DECLS: Main(CkArgMsg* impl_msg);
     */
    // Entry point registration at startup
    
    static int reg_Main_CkArgMsg();
    // Entry point index lookup
    
    inline static int idx_Main_CkArgMsg() {
      static int epidx = reg_Main_CkArgMsg();
      return epidx;
    }

    
    static int ckNew(CkArgMsg* impl_msg) { return idx_Main_CkArgMsg(); }
    
    static void _call_Main_CkArgMsg(void* impl_msg, void* impl_obj);
    
    static void _call_sdag_Main_CkArgMsg(void* impl_msg, void* impl_obj);
    /* DECLS: void timeStepComplete();
     */
    // Entry point registration at startup
    
    static int reg_timeStepComplete_void();
    // Entry point index lookup
    
    inline static int idx_timeStepComplete_void() {
      static int epidx = reg_timeStepComplete_void();
      return epidx;
    }

    
    inline static int idx_timeStepComplete(void (Main::*)() ) {
      return idx_timeStepComplete_void();
    }


    
    static int timeStepComplete() { return idx_timeStepComplete_void(); }
    
    static void _call_timeStepComplete_void(void* impl_msg, void* impl_obj);
    
    static void _call_sdag_timeStepComplete_void(void* impl_msg, void* impl_obj);
    /* DECLS: void reductionComplete(CkReductionMsg* impl_msg);
     */
    // Entry point registration at startup
    
    static int reg_reductionComplete_CkReductionMsg();
    // Entry point index lookup
    
    inline static int idx_reductionComplete_CkReductionMsg() {
      static int epidx = reg_reductionComplete_CkReductionMsg();
      return epidx;
    }

    
    inline static int idx_reductionComplete(void (Main::*)(CkReductionMsg* impl_msg) ) {
      return idx_reductionComplete_CkReductionMsg();
    }


    
    static int reductionComplete(CkReductionMsg* impl_msg) { return idx_reductionComplete_CkReductionMsg(); }
    
    static void _call_reductionComplete_CkReductionMsg(void* impl_msg, void* impl_obj);
    
    static void _call_sdag_reductionComplete_CkReductionMsg(void* impl_msg, void* impl_obj);
    /* DECLS: void allDone();
     */
    // Entry point registration at startup
    
    static int reg_allDone_void();
    // Entry point index lookup
    
    inline static int idx_allDone_void() {
      static int epidx = reg_allDone_void();
      return epidx;
    }

    
    inline static int idx_allDone(void (Main::*)() ) {
      return idx_allDone_void();
    }


    
    static int allDone() { return idx_allDone_void(); }
    
    static void _call_allDone_void(void* impl_msg, void* impl_obj);
    
    static void _call_sdag_allDone_void(void* impl_msg, void* impl_obj);
};
/* --------------- element proxy ------------------ */
class CProxy_Main:public CProxy_Chare{
  public:
    typedef Main local_t;
    typedef CkIndex_Main index_t;
    typedef CProxy_Main proxy_t;
    typedef CProxy_Main element_t;

    CProxy_Main(void) {};
    CProxy_Main(CkChareID __cid) : CProxy_Chare(__cid){  }
    CProxy_Main(const Chare *c) : CProxy_Chare(c){  }

    int ckIsDelegated(void) const
    { return CProxy_Chare::ckIsDelegated(); }
    inline CkDelegateMgr *ckDelegatedTo(void) const
    { return CProxy_Chare::ckDelegatedTo(); }
    inline CkDelegateData *ckDelegatedPtr(void) const
    { return CProxy_Chare::ckDelegatedPtr(); }
    CkGroupID ckDelegatedIdx(void) const
    { return CProxy_Chare::ckDelegatedIdx(); }

    inline void ckCheck(void) const
    { CProxy_Chare::ckCheck(); }
    const CkChareID &ckGetChareID(void) const
    { return CProxy_Chare::ckGetChareID(); }
    operator const CkChareID &(void) const
    { return ckGetChareID(); }

    void ckDelegate(CkDelegateMgr *dTo,CkDelegateData *dPtr=NULL)
    {       CProxy_Chare::ckDelegate(dTo,dPtr); }
    void ckUndelegate(void)
    {       CProxy_Chare::ckUndelegate(); }
    void pup(PUP::er &p)
    {       CProxy_Chare::pup(p);
    }

    void ckSetChareID(const CkChareID &c)
    {      CProxy_Chare::ckSetChareID(c); }
    Main *ckLocal(void) const
    { return (Main *)CkLocalChare(&ckGetChareID()); }
/* DECLS: Main(CkArgMsg* impl_msg);
 */
    static CkChareID ckNew(CkArgMsg* impl_msg, int onPE=CK_PE_ANY);
    static void ckNew(CkArgMsg* impl_msg, CkChareID* pcid, int onPE=CK_PE_ANY);

/* DECLS: void timeStepComplete();
 */
    
    void timeStepComplete(const CkEntryOptions *impl_e_opts=NULL);

/* DECLS: void reductionComplete(CkReductionMsg* impl_msg);
 */
    
    void reductionComplete(CkReductionMsg* impl_msg);

/* DECLS: void allDone();
 */
    
    void allDone(const CkEntryOptions *impl_e_opts=NULL);

};
#define Main_SDAG_CODE 
typedef CBaseT1<Chare, CProxy_Main>CBase_Main;

/* DECLS: array LuleshChare: ArrayElement{
LuleshChare(InitMsg* impl_msg);
void startTimeStep();
void allReduceDone();
void recvBoundaryData(BoundaryMsg* impl_msg);
void recvEdgeData(BoundaryMsg* impl_msg);
void recvCornerData(BoundaryMsg* impl_msg);
void terminate();
void runSimulation();
LuleshChare(CkMigrateMessage* impl_msg);
};
 */
 class LuleshChare;
 class CkIndex_LuleshChare;
 class CProxy_LuleshChare;
 class CProxyElement_LuleshChare;
 class CProxySection_LuleshChare;
/* --------------- index object ------------------ */
class CkIndex_LuleshChare:public CkIndex_ArrayElement{
  public:
    typedef LuleshChare local_t;
    typedef CkIndex_LuleshChare index_t;
    typedef CProxy_LuleshChare proxy_t;
    typedef CProxyElement_LuleshChare element_t;
    typedef CProxySection_LuleshChare section_t;

    static int __idx;
    static void __register(const char *s, size_t size);
    /* DECLS: LuleshChare(InitMsg* impl_msg);
     */
    // Entry point registration at startup
    
    static int reg_LuleshChare_InitMsg();
    // Entry point index lookup
    
    inline static int idx_LuleshChare_InitMsg() {
      static int epidx = reg_LuleshChare_InitMsg();
      return epidx;
    }

    
    static int ckNew(InitMsg* impl_msg) { return idx_LuleshChare_InitMsg(); }
    
    static void _call_LuleshChare_InitMsg(void* impl_msg, void* impl_obj);
    
    static void _call_sdag_LuleshChare_InitMsg(void* impl_msg, void* impl_obj);
    /* DECLS: void startTimeStep();
     */
    // Entry point registration at startup
    
    static int reg_startTimeStep_void();
    // Entry point index lookup
    
    inline static int idx_startTimeStep_void() {
      static int epidx = reg_startTimeStep_void();
      return epidx;
    }

    
    inline static int idx_startTimeStep(void (LuleshChare::*)() ) {
      return idx_startTimeStep_void();
    }


    
    static int startTimeStep() { return idx_startTimeStep_void(); }
    
    static void _call_startTimeStep_void(void* impl_msg, void* impl_obj);
    
    static void _call_sdag_startTimeStep_void(void* impl_msg, void* impl_obj);
    /* DECLS: void allReduceDone();
     */
    // Entry point registration at startup
    
    static int reg_allReduceDone_void();
    // Entry point index lookup
    
    inline static int idx_allReduceDone_void() {
      static int epidx = reg_allReduceDone_void();
      return epidx;
    }

    
    inline static int idx_allReduceDone(void (LuleshChare::*)() ) {
      return idx_allReduceDone_void();
    }


    
    static int allReduceDone() { return idx_allReduceDone_void(); }
    // Entry point registration at startup
    
    static int reg_redn_wrapper_allReduceDone_void();
    // Entry point index lookup
    
    inline static int idx_redn_wrapper_allReduceDone_void() {
      static int epidx = reg_redn_wrapper_allReduceDone_void();
      return epidx;
    }
    
    static int redn_wrapper_allReduceDone(CkReductionMsg* impl_msg) { return idx_redn_wrapper_allReduceDone_void(); }
    
    static void _call_redn_wrapper_allReduceDone_void(void* impl_msg, void* impl_obj_void);
    
    static void _call_allReduceDone_void(void* impl_msg, void* impl_obj);
    
    static void _call_sdag_allReduceDone_void(void* impl_msg, void* impl_obj);
    /* DECLS: void recvBoundaryData(BoundaryMsg* impl_msg);
     */
    // Entry point registration at startup
    
    static int reg_recvBoundaryData_BoundaryMsg();
    // Entry point index lookup
    
    inline static int idx_recvBoundaryData_BoundaryMsg() {
      static int epidx = reg_recvBoundaryData_BoundaryMsg();
      return epidx;
    }

    
    inline static int idx_recvBoundaryData(void (LuleshChare::*)(BoundaryMsg* impl_msg) ) {
      return idx_recvBoundaryData_BoundaryMsg();
    }


    
    static int recvBoundaryData(BoundaryMsg* impl_msg) { return idx_recvBoundaryData_BoundaryMsg(); }
    
    static void _call_recvBoundaryData_BoundaryMsg(void* impl_msg, void* impl_obj);
    
    static void _call_sdag_recvBoundaryData_BoundaryMsg(void* impl_msg, void* impl_obj);
    /* DECLS: void recvEdgeData(BoundaryMsg* impl_msg);
     */
    // Entry point registration at startup
    
    static int reg_recvEdgeData_BoundaryMsg();
    // Entry point index lookup
    
    inline static int idx_recvEdgeData_BoundaryMsg() {
      static int epidx = reg_recvEdgeData_BoundaryMsg();
      return epidx;
    }

    
    inline static int idx_recvEdgeData(void (LuleshChare::*)(BoundaryMsg* impl_msg) ) {
      return idx_recvEdgeData_BoundaryMsg();
    }


    
    static int recvEdgeData(BoundaryMsg* impl_msg) { return idx_recvEdgeData_BoundaryMsg(); }
    
    static void _call_recvEdgeData_BoundaryMsg(void* impl_msg, void* impl_obj);
    
    static void _call_sdag_recvEdgeData_BoundaryMsg(void* impl_msg, void* impl_obj);
    /* DECLS: void recvCornerData(BoundaryMsg* impl_msg);
     */
    // Entry point registration at startup
    
    static int reg_recvCornerData_BoundaryMsg();
    // Entry point index lookup
    
    inline static int idx_recvCornerData_BoundaryMsg() {
      static int epidx = reg_recvCornerData_BoundaryMsg();
      return epidx;
    }

    
    inline static int idx_recvCornerData(void (LuleshChare::*)(BoundaryMsg* impl_msg) ) {
      return idx_recvCornerData_BoundaryMsg();
    }


    
    static int recvCornerData(BoundaryMsg* impl_msg) { return idx_recvCornerData_BoundaryMsg(); }
    
    static void _call_recvCornerData_BoundaryMsg(void* impl_msg, void* impl_obj);
    
    static void _call_sdag_recvCornerData_BoundaryMsg(void* impl_msg, void* impl_obj);
    /* DECLS: void terminate();
     */
    // Entry point registration at startup
    
    static int reg_terminate_void();
    // Entry point index lookup
    
    inline static int idx_terminate_void() {
      static int epidx = reg_terminate_void();
      return epidx;
    }

    
    inline static int idx_terminate(void (LuleshChare::*)() ) {
      return idx_terminate_void();
    }


    
    static int terminate() { return idx_terminate_void(); }
    
    static void _call_terminate_void(void* impl_msg, void* impl_obj);
    
    static void _call_sdag_terminate_void(void* impl_msg, void* impl_obj);
    /* DECLS: void runSimulation();
     */
    // Entry point registration at startup
    
    static int reg_runSimulation_void();
    // Entry point index lookup
    
    inline static int idx_runSimulation_void() {
      static int epidx = reg_runSimulation_void();
      return epidx;
    }

    
    inline static int idx_runSimulation(void (LuleshChare::*)() ) {
      return idx_runSimulation_void();
    }


    
    static int runSimulation() { return idx_runSimulation_void(); }
    
    static void _call_runSimulation_void(void* impl_msg, void* impl_obj);
    
    static void _call_sdag_runSimulation_void(void* impl_msg, void* impl_obj);
    /* DECLS: LuleshChare(CkMigrateMessage* impl_msg);
     */
    // Entry point registration at startup
    
    static int reg_LuleshChare_CkMigrateMessage();
    // Entry point index lookup
    
    inline static int idx_LuleshChare_CkMigrateMessage() {
      static int epidx = reg_LuleshChare_CkMigrateMessage();
      return epidx;
    }

    
    static int ckNew(CkMigrateMessage* impl_msg) { return idx_LuleshChare_CkMigrateMessage(); }
    
    static void _call_LuleshChare_CkMigrateMessage(void* impl_msg, void* impl_obj);
    
    static void _call_sdag_LuleshChare_CkMigrateMessage(void* impl_msg, void* impl_obj);
};
/* --------------- element proxy ------------------ */
 class CProxyElement_LuleshChare : public CProxyElement_ArrayElement{
  public:
    typedef LuleshChare local_t;
    typedef CkIndex_LuleshChare index_t;
    typedef CProxy_LuleshChare proxy_t;
    typedef CProxyElement_LuleshChare element_t;
    typedef CProxySection_LuleshChare section_t;

    using array_index_t = CkArrayIndex3D;

    /* TRAM aggregators */

    CProxyElement_LuleshChare(void) {
    }
    CProxyElement_LuleshChare(const ArrayElement *e) : CProxyElement_ArrayElement(e){
    }

    void ckDelegate(CkDelegateMgr *dTo,CkDelegateData *dPtr=NULL)
    {       CProxyElement_ArrayElement::ckDelegate(dTo,dPtr); }
    void ckUndelegate(void)
    {       CProxyElement_ArrayElement::ckUndelegate(); }
    void pup(PUP::er &p)
    {       CProxyElement_ArrayElement::pup(p);
    }

    int ckIsDelegated(void) const
    { return CProxyElement_ArrayElement::ckIsDelegated(); }
    inline CkDelegateMgr *ckDelegatedTo(void) const
    { return CProxyElement_ArrayElement::ckDelegatedTo(); }
    inline CkDelegateData *ckDelegatedPtr(void) const
    { return CProxyElement_ArrayElement::ckDelegatedPtr(); }
    CkGroupID ckDelegatedIdx(void) const
    { return CProxyElement_ArrayElement::ckDelegatedIdx(); }

    inline void ckCheck(void) const
    { CProxyElement_ArrayElement::ckCheck(); }
    inline operator CkArrayID () const
    { return ckGetArrayID(); }
    inline CkArrayID ckGetArrayID(void) const
    { return CProxyElement_ArrayElement::ckGetArrayID(); }
    inline CkArray *ckLocalBranch(void) const
    { return CProxyElement_ArrayElement::ckLocalBranch(); }
    inline CkLocMgr *ckLocMgr(void) const
    { return CProxyElement_ArrayElement::ckLocMgr(); }

    inline static CkArrayID ckCreateEmptyArray(CkArrayOptions opts = CkArrayOptions())
    { return CProxyElement_ArrayElement::ckCreateEmptyArray(opts); }
    inline static void ckCreateEmptyArrayAsync(CkCallback cb, CkArrayOptions opts = CkArrayOptions())
    { CProxyElement_ArrayElement::ckCreateEmptyArrayAsync(cb, opts); }
    inline static CkArrayID ckCreateArray(CkArrayMessage *m,int ctor,const CkArrayOptions &opts)
    { return CProxyElement_ArrayElement::ckCreateArray(m,ctor,opts); }
    inline void ckInsertIdx(CkArrayMessage *m,int ctor,int onPe,const CkArrayIndex &idx)
    { CProxyElement_ArrayElement::ckInsertIdx(m,ctor,onPe,idx); }
    inline void doneInserting(void)
    { CProxyElement_ArrayElement::doneInserting(); }

    inline void ckBroadcast(CkArrayMessage *m, int ep, int opts=0) const
    { CProxyElement_ArrayElement::ckBroadcast(m,ep,opts); }
    inline void setReductionClient(CkReductionClientFn fn,void *param=NULL) const
    { CProxyElement_ArrayElement::setReductionClient(fn,param); }
    inline void ckSetReductionClient(CkReductionClientFn fn,void *param=NULL) const
    { CProxyElement_ArrayElement::ckSetReductionClient(fn,param); }
    inline void ckSetReductionClient(CkCallback *cb) const
    { CProxyElement_ArrayElement::ckSetReductionClient(cb); }

    inline void ckInsert(CkArrayMessage *m,int ctor,int onPe)
    { CProxyElement_ArrayElement::ckInsert(m,ctor,onPe); }
    inline void ckSend(CkArrayMessage *m, int ep, int opts = 0) const
    { CProxyElement_ArrayElement::ckSend(m,ep,opts); }
    inline void *ckSendSync(CkArrayMessage *m, int ep) const
    { return CProxyElement_ArrayElement::ckSendSync(m,ep); }
    inline const CkArrayIndex &ckGetIndex() const
    { return CProxyElement_ArrayElement::ckGetIndex(); }

    LuleshChare *ckLocal(void) const
    { return (LuleshChare *)CProxyElement_ArrayElement::ckLocal(); }

    CProxyElement_LuleshChare(const CkArrayID &aid,const CkArrayIndex3D &idx,CK_DELCTOR_PARAM)
        :CProxyElement_ArrayElement(aid,idx,CK_DELCTOR_ARGS)
    {
}
    CProxyElement_LuleshChare(const CkArrayID &aid,const CkArrayIndex3D &idx)
        :CProxyElement_ArrayElement(aid,idx)
    {
}

    CProxyElement_LuleshChare(const CkArrayID &aid,const CkArrayIndex &idx,CK_DELCTOR_PARAM)
        :CProxyElement_ArrayElement(aid,idx,CK_DELCTOR_ARGS)
    {
}
    CProxyElement_LuleshChare(const CkArrayID &aid,const CkArrayIndex &idx)
        :CProxyElement_ArrayElement(aid,idx)
    {
}
/* DECLS: LuleshChare(InitMsg* impl_msg);
 */
    
    void insert(InitMsg* impl_msg, int onPE=-1);
/* DECLS: void startTimeStep();
 */
    
    void startTimeStep(const CkEntryOptions *impl_e_opts=NULL) ;

/* DECLS: void allReduceDone();
 */
    
    void allReduceDone(const CkEntryOptions *impl_e_opts=NULL) ;

/* DECLS: void recvBoundaryData(BoundaryMsg* impl_msg);
 */
    
    void recvBoundaryData(BoundaryMsg* impl_msg) ;

/* DECLS: void recvEdgeData(BoundaryMsg* impl_msg);
 */
    
    void recvEdgeData(BoundaryMsg* impl_msg) ;

/* DECLS: void recvCornerData(BoundaryMsg* impl_msg);
 */
    
    void recvCornerData(BoundaryMsg* impl_msg) ;

/* DECLS: void terminate();
 */
    
    void terminate(const CkEntryOptions *impl_e_opts=NULL) ;

/* DECLS: void runSimulation();
 */
    
    void runSimulation(const CkEntryOptions *impl_e_opts=NULL) ;

/* DECLS: LuleshChare(CkMigrateMessage* impl_msg);
 */

};
/* ---------------- collective proxy -------------- */
 class CProxy_LuleshChare : public CProxy_ArrayElement{
  public:
    typedef LuleshChare local_t;
    typedef CkIndex_LuleshChare index_t;
    typedef CProxy_LuleshChare proxy_t;
    typedef CProxyElement_LuleshChare element_t;
    typedef CProxySection_LuleshChare section_t;

    using array_index_t = CkArrayIndex3D;
    CProxy_LuleshChare(void) {
    }
    CProxy_LuleshChare(const ArrayElement *e) : CProxy_ArrayElement(e){
    }

    void ckDelegate(CkDelegateMgr *dTo,CkDelegateData *dPtr=NULL)
    {       CProxy_ArrayElement::ckDelegate(dTo,dPtr); }
    void ckUndelegate(void)
    {       CProxy_ArrayElement::ckUndelegate(); }
    void pup(PUP::er &p)
    {       CProxy_ArrayElement::pup(p);
    }

    int ckIsDelegated(void) const
    { return CProxy_ArrayElement::ckIsDelegated(); }
    inline CkDelegateMgr *ckDelegatedTo(void) const
    { return CProxy_ArrayElement::ckDelegatedTo(); }
    inline CkDelegateData *ckDelegatedPtr(void) const
    { return CProxy_ArrayElement::ckDelegatedPtr(); }
    CkGroupID ckDelegatedIdx(void) const
    { return CProxy_ArrayElement::ckDelegatedIdx(); }

    inline void ckCheck(void) const
    { CProxy_ArrayElement::ckCheck(); }
    inline operator CkArrayID () const
    { return ckGetArrayID(); }
    inline CkArrayID ckGetArrayID(void) const
    { return CProxy_ArrayElement::ckGetArrayID(); }
    inline CkArray *ckLocalBranch(void) const
    { return CProxy_ArrayElement::ckLocalBranch(); }
    inline CkLocMgr *ckLocMgr(void) const
    { return CProxy_ArrayElement::ckLocMgr(); }

    inline static CkArrayID ckCreateEmptyArray(CkArrayOptions opts = CkArrayOptions())
    { return CProxy_ArrayElement::ckCreateEmptyArray(opts); }
    inline static void ckCreateEmptyArrayAsync(CkCallback cb, CkArrayOptions opts = CkArrayOptions())
    { CProxy_ArrayElement::ckCreateEmptyArrayAsync(cb, opts); }
    inline static CkArrayID ckCreateArray(CkArrayMessage *m,int ctor,const CkArrayOptions &opts)
    { return CProxy_ArrayElement::ckCreateArray(m,ctor,opts); }
    inline void ckInsertIdx(CkArrayMessage *m,int ctor,int onPe,const CkArrayIndex &idx)
    { CProxy_ArrayElement::ckInsertIdx(m,ctor,onPe,idx); }
    inline void doneInserting(void)
    { CProxy_ArrayElement::doneInserting(); }

    inline void ckBroadcast(CkArrayMessage *m, int ep, int opts=0) const
    { CProxy_ArrayElement::ckBroadcast(m,ep,opts); }
    inline void setReductionClient(CkReductionClientFn fn,void *param=NULL) const
    { CProxy_ArrayElement::setReductionClient(fn,param); }
    inline void ckSetReductionClient(CkReductionClientFn fn,void *param=NULL) const
    { CProxy_ArrayElement::ckSetReductionClient(fn,param); }
    inline void ckSetReductionClient(CkCallback *cb) const
    { CProxy_ArrayElement::ckSetReductionClient(cb); }

    // Empty array construction
    static CkArrayID ckNew(CkArrayOptions opts = CkArrayOptions()) { return ckCreateEmptyArray(opts); }
    static void      ckNew(CkCallback cb, CkArrayOptions opts = CkArrayOptions()) { ckCreateEmptyArrayAsync(cb, opts); }

    // Generalized array indexing:
    CProxyElement_LuleshChare operator [] (const CkArrayIndex3D &idx) const
    { return CProxyElement_LuleshChare(ckGetArrayID(), idx, CK_DELCTOR_CALL); }
    CProxyElement_LuleshChare operator() (const CkArrayIndex3D &idx) const
    { return CProxyElement_LuleshChare(ckGetArrayID(), idx, CK_DELCTOR_CALL); }
    CProxyElement_LuleshChare operator () (int i0,int i1,int i2) const 
        {return CProxyElement_LuleshChare(ckGetArrayID(), CkArrayIndex3D(i0,i1,i2), CK_DELCTOR_CALL);}
    CProxyElement_LuleshChare operator () (CkIndex3D idx) const 
        {return CProxyElement_LuleshChare(ckGetArrayID(), CkArrayIndex3D(idx), CK_DELCTOR_CALL);}
    CProxy_LuleshChare(const CkArrayID &aid,CK_DELCTOR_PARAM) 
        :CProxy_ArrayElement(aid,CK_DELCTOR_ARGS) {}
    CProxy_LuleshChare(const CkArrayID &aid) 
        :CProxy_ArrayElement(aid) {}
/* DECLS: LuleshChare(InitMsg* impl_msg);
 */
    
    static CkArrayID ckNew(InitMsg* impl_msg, const CkArrayOptions &opts = CkArrayOptions());
    static void      ckNew(InitMsg* impl_msg, const CkArrayOptions &opts, CkCallback _ck_array_creation_cb);
    static CkArrayID ckNew(InitMsg* impl_msg, const int s1, const int s2, const int s3);
    static void ckNew(InitMsg* impl_msg, const int s1, const int s2, const int s3, CkCallback _ck_array_creation_cb);

/* DECLS: void startTimeStep();
 */
    
    void startTimeStep(const CkEntryOptions *impl_e_opts=NULL) ;

/* DECLS: void allReduceDone();
 */
    
    void allReduceDone(const CkEntryOptions *impl_e_opts=NULL) ;

/* DECLS: void recvBoundaryData(BoundaryMsg* impl_msg);
 */
    
    void recvBoundaryData(BoundaryMsg* impl_msg) ;

/* DECLS: void recvEdgeData(BoundaryMsg* impl_msg);
 */
    
    void recvEdgeData(BoundaryMsg* impl_msg) ;

/* DECLS: void recvCornerData(BoundaryMsg* impl_msg);
 */
    
    void recvCornerData(BoundaryMsg* impl_msg) ;

/* DECLS: void terminate();
 */
    
    void terminate(const CkEntryOptions *impl_e_opts=NULL) ;

/* DECLS: void runSimulation();
 */
    
    void runSimulation(const CkEntryOptions *impl_e_opts=NULL) ;

/* DECLS: LuleshChare(CkMigrateMessage* impl_msg);
 */

};
/* ---------------- section proxy -------------- */
 class CProxySection_LuleshChare : public CProxySection_ArrayElement{
  public:
    typedef LuleshChare local_t;
    typedef CkIndex_LuleshChare index_t;
    typedef CProxy_LuleshChare proxy_t;
    typedef CProxyElement_LuleshChare element_t;
    typedef CProxySection_LuleshChare section_t;

    using array_index_t = CkArrayIndex3D;
    CProxySection_LuleshChare(void) {
    }

    void ckDelegate(CkDelegateMgr *dTo,CkDelegateData *dPtr=NULL)
    {       CProxySection_ArrayElement::ckDelegate(dTo,dPtr); }
    void ckUndelegate(void)
    {       CProxySection_ArrayElement::ckUndelegate(); }
    void pup(PUP::er &p)
    {       CProxySection_ArrayElement::pup(p);
    }

    int ckIsDelegated(void) const
    { return CProxySection_ArrayElement::ckIsDelegated(); }
    inline CkDelegateMgr *ckDelegatedTo(void) const
    { return CProxySection_ArrayElement::ckDelegatedTo(); }
    inline CkDelegateData *ckDelegatedPtr(void) const
    { return CProxySection_ArrayElement::ckDelegatedPtr(); }
    CkGroupID ckDelegatedIdx(void) const
    { return CProxySection_ArrayElement::ckDelegatedIdx(); }

    inline void ckCheck(void) const
    { CProxySection_ArrayElement::ckCheck(); }
    inline operator CkArrayID () const
    { return ckGetArrayID(); }
    inline CkArrayID ckGetArrayID(void) const
    { return CProxySection_ArrayElement::ckGetArrayID(); }
    inline CkArray *ckLocalBranch(void) const
    { return CProxySection_ArrayElement::ckLocalBranch(); }
    inline CkLocMgr *ckLocMgr(void) const
    { return CProxySection_ArrayElement::ckLocMgr(); }

    inline static CkArrayID ckCreateEmptyArray(CkArrayOptions opts = CkArrayOptions())
    { return CProxySection_ArrayElement::ckCreateEmptyArray(opts); }
    inline static void ckCreateEmptyArrayAsync(CkCallback cb, CkArrayOptions opts = CkArrayOptions())
    { CProxySection_ArrayElement::ckCreateEmptyArrayAsync(cb, opts); }
    inline static CkArrayID ckCreateArray(CkArrayMessage *m,int ctor,const CkArrayOptions &opts)
    { return CProxySection_ArrayElement::ckCreateArray(m,ctor,opts); }
    inline void ckInsertIdx(CkArrayMessage *m,int ctor,int onPe,const CkArrayIndex &idx)
    { CProxySection_ArrayElement::ckInsertIdx(m,ctor,onPe,idx); }
    inline void doneInserting(void)
    { CProxySection_ArrayElement::doneInserting(); }

    inline void ckBroadcast(CkArrayMessage *m, int ep, int opts=0) const
    { CProxySection_ArrayElement::ckBroadcast(m,ep,opts); }
    inline void setReductionClient(CkReductionClientFn fn,void *param=NULL) const
    { CProxySection_ArrayElement::setReductionClient(fn,param); }
    inline void ckSetReductionClient(CkReductionClientFn fn,void *param=NULL) const
    { CProxySection_ArrayElement::ckSetReductionClient(fn,param); }
    inline void ckSetReductionClient(CkCallback *cb) const
    { CProxySection_ArrayElement::ckSetReductionClient(cb); }

    inline void ckSend(CkArrayMessage *m, int ep, int opts = 0)
    { CProxySection_ArrayElement::ckSend(m,ep,opts); }
    inline CkSectionInfo &ckGetSectionInfo()
    { return CProxySection_ArrayElement::ckGetSectionInfo(); }
    inline CkSectionID *ckGetSectionIDs()
    { return CProxySection_ArrayElement::ckGetSectionIDs(); }
    inline CkSectionID &ckGetSectionID()
    { return CProxySection_ArrayElement::ckGetSectionID(); }
    inline CkSectionID &ckGetSectionID(int i)
    { return CProxySection_ArrayElement::ckGetSectionID(i); }
    inline CkArrayID ckGetArrayIDn(int i) const
    { return CProxySection_ArrayElement::ckGetArrayIDn(i); } 
    inline CkArrayIndex *ckGetArrayElements() const
    { return CProxySection_ArrayElement::ckGetArrayElements(); }
    inline CkArrayIndex *ckGetArrayElements(int i) const
    { return CProxySection_ArrayElement::ckGetArrayElements(i); }
    inline int ckGetNumElements() const
    { return CProxySection_ArrayElement::ckGetNumElements(); } 
    inline int ckGetNumElements(int i) const
    { return CProxySection_ArrayElement::ckGetNumElements(i); }    // Generalized array indexing:
    CProxyElement_LuleshChare operator [] (const CkArrayIndex3D &idx) const
        {return CProxyElement_LuleshChare(ckGetArrayID(), idx, CK_DELCTOR_CALL);}
    CProxyElement_LuleshChare operator() (const CkArrayIndex3D &idx) const
        {return CProxyElement_LuleshChare(ckGetArrayID(), idx, CK_DELCTOR_CALL);}
    CProxyElement_LuleshChare operator () (int idx) const 
        {return CProxyElement_LuleshChare(ckGetArrayID(), *(CkArrayIndex3D*)&ckGetArrayElements()[idx], CK_DELCTOR_CALL);}
    static CkSectionID ckNew(const CkArrayID &aid, CkArrayIndex3D *elems, int nElems, int factor=USE_DEFAULT_BRANCH_FACTOR) {
      return CkSectionID(aid, elems, nElems, factor);
    } 
    static CkSectionID ckNew(const CkArrayID &aid, const std::vector<CkArrayIndex3D> &elems, int factor=USE_DEFAULT_BRANCH_FACTOR) {
      return CkSectionID(aid, elems, factor);
    } 
    static CkSectionID ckNew(const CkArrayID &aid, int l1, int u1, int s1, int l2, int u2, int s2, int l3, int u3, int s3, int factor=USE_DEFAULT_BRANCH_FACTOR) {
      std::vector<CkArrayIndex3D> al;
      for (int i=l1; i<=u1; i+=s1) 
        for (int j=l2; j<=u2; j+=s2) 
          for (int k=l3; k<=u3; k+=s3) 
          al.emplace_back(i, j, k);
      return CkSectionID(aid, al, factor);
    } 
    CProxySection_LuleshChare(const CkArrayID &aid, CkArrayIndex *elems, int nElems, CK_DELCTOR_PARAM) 
        :CProxySection_ArrayElement(aid,elems,nElems,CK_DELCTOR_ARGS) {}
    CProxySection_LuleshChare(const CkArrayID &aid, const std::vector<CkArrayIndex> &elems, CK_DELCTOR_PARAM) 
        :CProxySection_ArrayElement(aid,elems,CK_DELCTOR_ARGS) {}
    CProxySection_LuleshChare(const CkArrayID &aid, CkArrayIndex *elems, int nElems, int factor=USE_DEFAULT_BRANCH_FACTOR) 
        :CProxySection_ArrayElement(aid,elems,nElems, factor) {}
    CProxySection_LuleshChare(const CkArrayID &aid, const std::vector<CkArrayIndex> &elems, int factor=USE_DEFAULT_BRANCH_FACTOR) 
        :CProxySection_ArrayElement(aid,elems, factor) { ckAutoDelegate(); }
    CProxySection_LuleshChare(const CkSectionID &sid)  
        :CProxySection_ArrayElement(sid) { ckAutoDelegate(); }
    CProxySection_LuleshChare(int n, const CkArrayID *aid, CkArrayIndex const * const *elems, const int *nElems, CK_DELCTOR_PARAM) 
        :CProxySection_ArrayElement(n,aid,elems,nElems,CK_DELCTOR_ARGS) {}
    CProxySection_LuleshChare(const std::vector<CkArrayID> &aid, const std::vector<std::vector<CkArrayIndex> > &elems, CK_DELCTOR_PARAM) 
        :CProxySection_ArrayElement(aid,elems,CK_DELCTOR_ARGS) {}
    CProxySection_LuleshChare(int n, const CkArrayID *aid, CkArrayIndex const * const *elems, const int *nElems) 
        :CProxySection_ArrayElement(n,aid,elems,nElems) { ckAutoDelegate(); }
    CProxySection_LuleshChare(const std::vector<CkArrayID> &aid, const std::vector<std::vector<CkArrayIndex> > &elems) 
        :CProxySection_ArrayElement(aid,elems) { ckAutoDelegate(); }
    CProxySection_LuleshChare(int n, const CkArrayID *aid, CkArrayIndex const * const *elems, const int *nElems, int factor) 
        :CProxySection_ArrayElement(n,aid,elems,nElems, factor) { ckAutoDelegate(); }
    CProxySection_LuleshChare(const std::vector<CkArrayID> &aid, const std::vector<std::vector<CkArrayIndex> > &elems, int factor) 
        :CProxySection_ArrayElement(aid,elems, factor) { ckAutoDelegate(); }
    static CkSectionID ckNew(const CkArrayID &aid, CkArrayIndex *elems, int nElems) {
      return CkSectionID(aid, elems, nElems);
    } 
    static CkSectionID ckNew(const CkArrayID &aid, const std::vector<CkArrayIndex> &elems) {
       return CkSectionID(aid, elems);
    } 
    static CkSectionID ckNew(const CkArrayID &aid, CkArrayIndex *elems, int nElems, int factor) {
      return CkSectionID(aid, elems, nElems, factor);
    } 
    static CkSectionID ckNew(const CkArrayID &aid, const std::vector<CkArrayIndex> &elems, int factor) {
      return CkSectionID(aid, elems, factor);
    } 
    void ckAutoDelegate(int opts=1) {
      if(ckIsDelegated()) return;
      CProxySection_ArrayElement::ckAutoDelegate(opts);
    } 
    void setReductionClient(CkCallback *cb) {
      CProxySection_ArrayElement::setReductionClient(cb);
    } 
    void resetSection() {
      CProxySection_ArrayElement::resetSection();
    } 
    static void contribute(CkSectionInfo &sid, int userData=-1, int fragSize=-1);
    static void contribute(int dataSize,void *data,CkReduction::reducerType type, CkSectionInfo &sid, int userData=-1, int fragSize=-1);
    template <typename T>
    static void contribute(std::vector<T> &data, CkReduction::reducerType type, CkSectionInfo &sid, int userData=-1, int fragSize=-1);
    static void contribute(CkSectionInfo &sid, const CkCallback &cb, int userData=-1, int fragSize=-1);
    static void contribute(int dataSize,void *data,CkReduction::reducerType type, CkSectionInfo &sid, const CkCallback &cb, int userData=-1, int fragSize=-1);
    template <typename T>
    static void contribute(std::vector<T> &data, CkReduction::reducerType type, CkSectionInfo &sid, const CkCallback &cb, int userData=-1, int fragSize=-1);
/* DECLS: LuleshChare(InitMsg* impl_msg);
 */
    

/* DECLS: void startTimeStep();
 */
    
    void startTimeStep(const CkEntryOptions *impl_e_opts=NULL) ;

/* DECLS: void allReduceDone();
 */
    
    void allReduceDone(const CkEntryOptions *impl_e_opts=NULL) ;

/* DECLS: void recvBoundaryData(BoundaryMsg* impl_msg);
 */
    
    void recvBoundaryData(BoundaryMsg* impl_msg) ;

/* DECLS: void recvEdgeData(BoundaryMsg* impl_msg);
 */
    
    void recvEdgeData(BoundaryMsg* impl_msg) ;

/* DECLS: void recvCornerData(BoundaryMsg* impl_msg);
 */
    
    void recvCornerData(BoundaryMsg* impl_msg) ;

/* DECLS: void terminate();
 */
    
    void terminate(const CkEntryOptions *impl_e_opts=NULL) ;

/* DECLS: void runSimulation();
 */
    
    void runSimulation(const CkEntryOptions *impl_e_opts=NULL) ;

/* DECLS: LuleshChare(CkMigrateMessage* impl_msg);
 */

};
#define LuleshChare_SDAG_CODE                                                  \
public:                                                                        \
  void runSimulation();                                                        \
  void _sdag_fnc_runSimulation();                                              \
private:                                                                       \
  void runSimulation_end();                                                    \
  void _slist_0();                                                             \
  void _slist_0_end();                                                         \
  void _serial_0();                                                            \
  void _for_0();                                                               \
  void _for_0_end();                                                           \
  void _slist_1();                                                             \
  void _slist_1_end();                                                         \
  void _serial_1();                                                            \
  SDAG::Continuation* _when_0();                                               \
  void _when_0_end();                                                          \
  void _serial_2();                                                            \
  void _serial_3();                                                            \
public:                                                                        \
  void allReduceDone(Closure_LuleshChare::allReduceDone_3_closure* genClosure);\
  void allReduceDone();                                                        \
public:                                                                        \
  SDAG::dep_ptr __dep;                                                         \
  void _sdag_init();                                                           \
  void __sdag_init();                                                          \
public:                                                                        \
  void _sdag_pup(PUP::er &p);                                                  \
  void __sdag_pup(PUP::er &p) { }                                              \
  static void __sdag_register();                                               \
  static int _sdag_idx_LuleshChare_init();                                     \
  static int _sdag_reg_LuleshChare_init();                                     \
  static int _sdag_idx_LuleshChare_compute();                                  \
  static int _sdag_reg_LuleshChare_compute();                                  \
  static int _sdag_idx_LuleshChare_continue();                                 \
  static int _sdag_reg_LuleshChare_continue();                                 \
  static int _sdag_idx_LuleshChare_finish();                                   \
  static int _sdag_reg_LuleshChare_finish();                                   \

typedef CBaseT1<ArrayElementT<CkIndex3D>, CProxy_LuleshChare>CBase_LuleshChare;



















/* ---------------- method closures -------------- */
class Closure_Main {
  public:


    struct timeStepComplete_2_closure;



    struct allDone_4_closure;

};

/* ---------------- method closures -------------- */
class Closure_LuleshChare {
  public:


    struct startTimeStep_2_closure;


    struct allReduceDone_3_closure;





    struct terminate_7_closure;


    struct runSimulation_8_closure;


};

extern void _registerlulesh(void);
extern "C" void CkRegisterMainModule(void);
#endif
