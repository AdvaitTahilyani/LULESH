

















/* ---------------- method closures -------------- */
#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_Main::timeStepComplete_2_closure : public SDAG::Closure {
      

      timeStepComplete_2_closure() {
        init();
      }
      timeStepComplete_2_closure(CkMigrateMessage*) {
        init();
      }
            void pup(PUP::er& __p) {
        packClosure(__p);
      }
      virtual ~timeStepComplete_2_closure() {
      }
      PUPable_decl(SINGLE_ARG(timeStepComplete_2_closure));
    };
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_Main::allDone_4_closure : public SDAG::Closure {
      

      allDone_4_closure() {
        init();
      }
      allDone_4_closure(CkMigrateMessage*) {
        init();
      }
            void pup(PUP::er& __p) {
        packClosure(__p);
      }
      virtual ~allDone_4_closure() {
      }
      PUPable_decl(SINGLE_ARG(allDone_4_closure));
    };
#endif /* CK_TEMPLATES_ONLY */


/* ---------------- method closures -------------- */
#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_LuleshChare::startTimeStep_2_closure : public SDAG::Closure {
      

      startTimeStep_2_closure() {
        init();
      }
      startTimeStep_2_closure(CkMigrateMessage*) {
        init();
      }
            void pup(PUP::er& __p) {
        packClosure(__p);
      }
      virtual ~startTimeStep_2_closure() {
      }
      PUPable_decl(SINGLE_ARG(startTimeStep_2_closure));
    };
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_LuleshChare::allReduceDone_3_closure : public SDAG::Closure {
      

      allReduceDone_3_closure() {
        init();
      }
      allReduceDone_3_closure(CkMigrateMessage*) {
        init();
      }
            void pup(PUP::er& __p) {
        packClosure(__p);
      }
      virtual ~allReduceDone_3_closure() {
      }
      PUPable_decl(SINGLE_ARG(allReduceDone_3_closure));
    };
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_LuleshChare::terminate_7_closure : public SDAG::Closure {
      

      terminate_7_closure() {
        init();
      }
      terminate_7_closure(CkMigrateMessage*) {
        init();
      }
            void pup(PUP::er& __p) {
        packClosure(__p);
      }
      virtual ~terminate_7_closure() {
      }
      PUPable_decl(SINGLE_ARG(terminate_7_closure));
    };
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_LuleshChare::runSimulation_8_closure : public SDAG::Closure {
      

      runSimulation_8_closure() {
        init();
      }
      runSimulation_8_closure(CkMigrateMessage*) {
        init();
      }
            void pup(PUP::er& __p) {
        packClosure(__p);
      }
      virtual ~runSimulation_8_closure() {
      }
      PUPable_decl(SINGLE_ARG(runSimulation_8_closure));
    };
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */


/* DEFS: readonly CProxy_Main mainProxy;
 */
extern CProxy_Main mainProxy;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_mainProxy(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|mainProxy;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly CProxy_LuleshChare luleshArray;
 */
extern CProxy_LuleshChare luleshArray;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_luleshArray(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|luleshArray;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int numElements;
 */
extern int numElements;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_numElements(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|numElements;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int nx;
 */
extern int nx;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_nx(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|nx;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int tp;
 */
extern int tp;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_tp(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|tp;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int numReg;
 */
extern int numReg;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_numReg(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|numReg;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int balance;
 */
extern int balance;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_balance(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|balance;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int cost;
 */
extern int cost;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_cost(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|cost;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int its;
 */
extern int its;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_its(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|its;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int quiet;
 */
extern int quiet;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_quiet(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|quiet;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int showProg;
 */
extern int showProg;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_showProg(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|showProg;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int viz;
 */
extern int viz;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_viz(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|viz;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int numFiles;
 */
extern int numFiles;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_numFiles(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|numFiles;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly double stoptime;
 */
extern double stoptime;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_stoptime(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|stoptime;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly double dtfixed;
 */
extern double dtfixed;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_dtfixed(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|dtfixed;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: message BoundaryMsg{
int msgType;
int faceId;
int numFields;
int dataSize;
double data[];
}
;
 */
#ifndef CK_TEMPLATES_ONLY
void *CMessage_BoundaryMsg::operator new(size_t s){
  return BoundaryMsg::alloc(__idx, s, 0, 0, GroupDepNum{});
}
void *CMessage_BoundaryMsg::operator new(size_t s, int* sz){
  return BoundaryMsg::alloc(__idx, s, sz, 0, GroupDepNum{});
}
void *CMessage_BoundaryMsg::operator new(size_t s, int* sz,const int pb){
  return BoundaryMsg::alloc(__idx, s, sz, pb, GroupDepNum{});
}
void *CMessage_BoundaryMsg::operator new(size_t s, int* sz,const int pb, const GroupDepNum groupDepNum){
  return BoundaryMsg::alloc(__idx, s, sz, pb, groupDepNum);
}
void *CMessage_BoundaryMsg::operator new(size_t s, int sz0) {
  int sizes[1];
  sizes[0] = sz0;
  return BoundaryMsg::alloc(__idx, s, sizes, 0, GroupDepNum{});
}
void *CMessage_BoundaryMsg::operator new(size_t s, int sz0, const int p) {
  int sizes[1];
  sizes[0] = sz0;
  return BoundaryMsg::alloc(__idx, s, sizes, p, GroupDepNum{});
}
void *CMessage_BoundaryMsg::operator new(size_t s, int sz0, const int p, const GroupDepNum groupDepNum) {
  int sizes[1];
  sizes[0] = sz0;
  return BoundaryMsg::alloc(__idx, s, sizes, p, groupDepNum);
}
void* CMessage_BoundaryMsg::alloc(int msgnum, size_t sz, int *sizes, int pb, GroupDepNum groupDepNum) {
  CkpvAccess(_offsets)[0] = ALIGN_DEFAULT(sz);
  if(sizes==0)
    CkpvAccess(_offsets)[1] = CkpvAccess(_offsets)[0];
  else
    CkpvAccess(_offsets)[1] = CkpvAccess(_offsets)[0] + ALIGN_DEFAULT(sizeof(double)*sizes[0]);
  return CkAllocMsg(msgnum, CkpvAccess(_offsets)[1], pb, groupDepNum);
}
CMessage_BoundaryMsg::CMessage_BoundaryMsg() {
BoundaryMsg *newmsg = (BoundaryMsg *)this;
  newmsg->data = (double *) ((char *)newmsg + CkpvAccess(_offsets)[0]);
}
void CMessage_BoundaryMsg::dealloc(void *p) {
  CkFreeMsg(p);
}
void* CMessage_BoundaryMsg::pack(BoundaryMsg *msg) {
  msg->data = (double *) ((char *)msg->data - (char *)msg);
  return (void *) msg;
}
BoundaryMsg* CMessage_BoundaryMsg::unpack(void* buf) {
  BoundaryMsg *msg = (BoundaryMsg *) buf;
  msg->data = (double *) ((size_t)msg->data + (char *)msg);
  return msg;
}
int CMessage_BoundaryMsg::__idx=0;
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: message ReductionMsg{
double dtcourant;
double dthydro;
double gnewdt;
int elemId;
}
;
 */
#ifndef CK_TEMPLATES_ONLY
void *CMessage_ReductionMsg::operator new(size_t s){
  return ReductionMsg::alloc(__idx, s, 0, 0, GroupDepNum{});
}
void *CMessage_ReductionMsg::operator new(size_t s, int* sz){
  return ReductionMsg::alloc(__idx, s, sz, 0, GroupDepNum{});
}
void *CMessage_ReductionMsg::operator new(size_t s, int* sz,const int pb){
  return ReductionMsg::alloc(__idx, s, sz, pb, GroupDepNum{});
}
void *CMessage_ReductionMsg::operator new(size_t s, int* sz,const int pb, const GroupDepNum groupDepNum){
  return ReductionMsg::alloc(__idx, s, sz, pb, groupDepNum);
}
void *CMessage_ReductionMsg::operator new(size_t s, const int p) {
  return ReductionMsg::alloc(__idx, s, 0, p, GroupDepNum{});
}
void *CMessage_ReductionMsg::operator new(size_t s, const int p, const GroupDepNum groupDepNum) {
  return ReductionMsg::alloc(__idx, s, 0, p, groupDepNum);
}
void* CMessage_ReductionMsg::alloc(int msgnum, size_t sz, int *sizes, int pb, GroupDepNum groupDepNum) {
  CkpvAccess(_offsets)[0] = ALIGN_DEFAULT(sz);
  return CkAllocMsg(msgnum, CkpvAccess(_offsets)[0], pb, groupDepNum);
}
CMessage_ReductionMsg::CMessage_ReductionMsg() {
ReductionMsg *newmsg = (ReductionMsg *)this;
}
void CMessage_ReductionMsg::dealloc(void *p) {
  CkFreeMsg(p);
}
void* CMessage_ReductionMsg::pack(ReductionMsg *msg) {
  return (void *) msg;
}
ReductionMsg* CMessage_ReductionMsg::unpack(void* buf) {
  ReductionMsg *msg = (ReductionMsg *) buf;
  return msg;
}
int CMessage_ReductionMsg::__idx=0;
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: message InitMsg{
double einit;
}
;
 */
#ifndef CK_TEMPLATES_ONLY
void *CMessage_InitMsg::operator new(size_t s){
  return InitMsg::alloc(__idx, s, 0, 0, GroupDepNum{});
}
void *CMessage_InitMsg::operator new(size_t s, int* sz){
  return InitMsg::alloc(__idx, s, sz, 0, GroupDepNum{});
}
void *CMessage_InitMsg::operator new(size_t s, int* sz,const int pb){
  return InitMsg::alloc(__idx, s, sz, pb, GroupDepNum{});
}
void *CMessage_InitMsg::operator new(size_t s, int* sz,const int pb, const GroupDepNum groupDepNum){
  return InitMsg::alloc(__idx, s, sz, pb, groupDepNum);
}
void *CMessage_InitMsg::operator new(size_t s, const int p) {
  return InitMsg::alloc(__idx, s, 0, p, GroupDepNum{});
}
void *CMessage_InitMsg::operator new(size_t s, const int p, const GroupDepNum groupDepNum) {
  return InitMsg::alloc(__idx, s, 0, p, groupDepNum);
}
void* CMessage_InitMsg::alloc(int msgnum, size_t sz, int *sizes, int pb, GroupDepNum groupDepNum) {
  CkpvAccess(_offsets)[0] = ALIGN_DEFAULT(sz);
  return CkAllocMsg(msgnum, CkpvAccess(_offsets)[0], pb, groupDepNum);
}
CMessage_InitMsg::CMessage_InitMsg() {
InitMsg *newmsg = (InitMsg *)this;
}
void CMessage_InitMsg::dealloc(void *p) {
  CkFreeMsg(p);
}
void* CMessage_InitMsg::pack(InitMsg *msg) {
  return (void *) msg;
}
InitMsg* CMessage_InitMsg::unpack(void* buf) {
  InitMsg *msg = (InitMsg *) buf;
  return msg;
}
int CMessage_InitMsg::__idx=0;
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: mainchare Main: Chare{
Main(CkArgMsg* impl_msg);
void timeStepComplete();
void reductionComplete(CkReductionMsg* impl_msg);
void allDone();
};
 */
#ifndef CK_TEMPLATES_ONLY
 int CkIndex_Main::__idx=0;
#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
/* DEFS: Main(CkArgMsg* impl_msg);
 */
CkChareID CProxy_Main::ckNew(CkArgMsg* impl_msg, int impl_onPE)
{
  CkChareID impl_ret;
  CkCreateChare(CkIndex_Main::__idx, CkIndex_Main::idx_Main_CkArgMsg(), impl_msg, &impl_ret, impl_onPE);
  return impl_ret;
}
void CProxy_Main::ckNew(CkArgMsg* impl_msg, CkChareID* pcid, int impl_onPE)
{
  CkCreateChare(CkIndex_Main::__idx, CkIndex_Main::idx_Main_CkArgMsg(), impl_msg, pcid, impl_onPE);
}

// Entry point registration function
int CkIndex_Main::reg_Main_CkArgMsg() {
  int epidx = CkRegisterEp("Main(CkArgMsg* impl_msg)",
      reinterpret_cast<CkCallFnPtr>(_call_Main_CkArgMsg), CMessage_CkArgMsg::__idx, __idx, 0);
  CkRegisterMessagePupFn(epidx, (CkMessagePupFn)CkArgMsg::ckDebugPup);
  return epidx;
}

void CkIndex_Main::_call_Main_CkArgMsg(void* impl_msg, void* impl_obj_void)
{
  Main* impl_obj = static_cast<Main*>(impl_obj_void);
  new (impl_obj_void) Main((CkArgMsg*)impl_msg);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void timeStepComplete();
 */
void CProxy_Main::timeStepComplete(const CkEntryOptions *impl_e_opts)
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  if (ckIsDelegated()) {
    int destPE=CkChareMsgPrep(CkIndex_Main::idx_timeStepComplete_void(), impl_msg, &ckGetChareID());
    if (destPE!=-1) ckDelegatedTo()->ChareSend(ckDelegatedPtr(),CkIndex_Main::idx_timeStepComplete_void(), impl_msg, &ckGetChareID(),destPE);
  } else {
    CkSendMsg(CkIndex_Main::idx_timeStepComplete_void(), impl_msg, &ckGetChareID(),0);
  }
}

// Entry point registration function
int CkIndex_Main::reg_timeStepComplete_void() {
  int epidx = CkRegisterEp("timeStepComplete()",
      reinterpret_cast<CkCallFnPtr>(_call_timeStepComplete_void), 0, __idx, 0);
  return epidx;
}

void CkIndex_Main::_call_timeStepComplete_void(void* impl_msg, void* impl_obj_void)
{
  Main* impl_obj = static_cast<Main*>(impl_obj_void);
  impl_obj->timeStepComplete();
  if(UsrToEnv(impl_msg)->isVarSysMsg() == 0)
    CkFreeSysMsg(impl_msg);
}
PUPable_def(SINGLE_ARG(Closure_Main::timeStepComplete_2_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void reductionComplete(CkReductionMsg* impl_msg);
 */
void CProxy_Main::reductionComplete(CkReductionMsg* impl_msg)
{
  ckCheck();
  if (ckIsDelegated()) {
    int destPE=CkChareMsgPrep(CkIndex_Main::idx_reductionComplete_CkReductionMsg(), impl_msg, &ckGetChareID());
    if (destPE!=-1) ckDelegatedTo()->ChareSend(ckDelegatedPtr(),CkIndex_Main::idx_reductionComplete_CkReductionMsg(), impl_msg, &ckGetChareID(),destPE);
  } else {
    CkSendMsg(CkIndex_Main::idx_reductionComplete_CkReductionMsg(), impl_msg, &ckGetChareID(),0);
  }
}

// Entry point registration function
int CkIndex_Main::reg_reductionComplete_CkReductionMsg() {
  int epidx = CkRegisterEp("reductionComplete(CkReductionMsg* impl_msg)",
      reinterpret_cast<CkCallFnPtr>(_call_reductionComplete_CkReductionMsg), CMessage_CkReductionMsg::__idx, __idx, 0);
  CkRegisterMessagePupFn(epidx, (CkMessagePupFn)CkReductionMsg::ckDebugPup);
  return epidx;
}

void CkIndex_Main::_call_reductionComplete_CkReductionMsg(void* impl_msg, void* impl_obj_void)
{
  Main* impl_obj = static_cast<Main*>(impl_obj_void);
  impl_obj->reductionComplete((CkReductionMsg*)impl_msg);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void allDone();
 */
void CProxy_Main::allDone(const CkEntryOptions *impl_e_opts)
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  if (ckIsDelegated()) {
    int destPE=CkChareMsgPrep(CkIndex_Main::idx_allDone_void(), impl_msg, &ckGetChareID());
    if (destPE!=-1) ckDelegatedTo()->ChareSend(ckDelegatedPtr(),CkIndex_Main::idx_allDone_void(), impl_msg, &ckGetChareID(),destPE);
  } else {
    CkSendMsg(CkIndex_Main::idx_allDone_void(), impl_msg, &ckGetChareID(),0);
  }
}

// Entry point registration function
int CkIndex_Main::reg_allDone_void() {
  int epidx = CkRegisterEp("allDone()",
      reinterpret_cast<CkCallFnPtr>(_call_allDone_void), 0, __idx, 0);
  return epidx;
}

void CkIndex_Main::_call_allDone_void(void* impl_msg, void* impl_obj_void)
{
  Main* impl_obj = static_cast<Main*>(impl_obj_void);
  impl_obj->allDone();
  if(UsrToEnv(impl_msg)->isVarSysMsg() == 0)
    CkFreeSysMsg(impl_msg);
}
PUPable_def(SINGLE_ARG(Closure_Main::allDone_4_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void CkIndex_Main::__register(const char *s, size_t size) {
  __idx = CkRegisterChare(s, size, TypeMainChare);
  CkRegisterBase(__idx, CkIndex_Chare::__idx);
  // REG: Main(CkArgMsg* impl_msg);
  idx_Main_CkArgMsg();
  CkRegisterMainChare(__idx, idx_Main_CkArgMsg());

  // REG: void timeStepComplete();
  idx_timeStepComplete_void();

  // REG: void reductionComplete(CkReductionMsg* impl_msg);
  idx_reductionComplete_CkReductionMsg();

  // REG: void allDone();
  idx_allDone_void();

}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: array LuleshChare: ArrayElement{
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
#ifndef CK_TEMPLATES_ONLY
 int CkIndex_LuleshChare::__idx=0;
#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void CProxySection_LuleshChare::contribute(CkSectionInfo &sid, int userData, int fragSize)
{
   CkArray *ckarr = CProxy_CkArray(sid.get_aid()).ckLocalBranch();
   CkMulticastMgr *mCastGrp = CProxy_CkMulticastMgr(ckarr->getmCastMgr()).ckLocalBranch();
   mCastGrp->contribute(sid, userData, fragSize);
}

void CProxySection_LuleshChare::contribute(int dataSize,void *data,CkReduction::reducerType type, CkSectionInfo &sid, int userData, int fragSize)
{
   CkArray *ckarr = CProxy_CkArray(sid.get_aid()).ckLocalBranch();
   CkMulticastMgr *mCastGrp = CProxy_CkMulticastMgr(ckarr->getmCastMgr()).ckLocalBranch();
   mCastGrp->contribute(dataSize, data, type, sid, userData, fragSize);
}

template <typename T>
void CProxySection_LuleshChare::contribute(std::vector<T> &data, CkReduction::reducerType type, CkSectionInfo &sid, int userData, int fragSize)
{
   CkArray *ckarr = CProxy_CkArray(sid.get_aid()).ckLocalBranch();
   CkMulticastMgr *mCastGrp = CProxy_CkMulticastMgr(ckarr->getmCastMgr()).ckLocalBranch();
   mCastGrp->contribute(data, type, sid, userData, fragSize);
}

void CProxySection_LuleshChare::contribute(CkSectionInfo &sid, const CkCallback &cb, int userData, int fragSize)
{
   CkArray *ckarr = CProxy_CkArray(sid.get_aid()).ckLocalBranch();
   CkMulticastMgr *mCastGrp = CProxy_CkMulticastMgr(ckarr->getmCastMgr()).ckLocalBranch();
   mCastGrp->contribute(sid, cb, userData, fragSize);
}

void CProxySection_LuleshChare::contribute(int dataSize,void *data,CkReduction::reducerType type, CkSectionInfo &sid, const CkCallback &cb, int userData, int fragSize)
{
   CkArray *ckarr = CProxy_CkArray(sid.get_aid()).ckLocalBranch();
   CkMulticastMgr *mCastGrp = CProxy_CkMulticastMgr(ckarr->getmCastMgr()).ckLocalBranch();
   mCastGrp->contribute(dataSize, data, type, sid, cb, userData, fragSize);
}

template <typename T>
void CProxySection_LuleshChare::contribute(std::vector<T> &data, CkReduction::reducerType type, CkSectionInfo &sid, const CkCallback &cb, int userData, int fragSize)
{
   CkArray *ckarr = CProxy_CkArray(sid.get_aid()).ckLocalBranch();
   CkMulticastMgr *mCastGrp = CProxy_CkMulticastMgr(ckarr->getmCastMgr()).ckLocalBranch();
   mCastGrp->contribute(data, type, sid, cb, userData, fragSize);
}

#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
/* DEFS: LuleshChare(InitMsg* impl_msg);
 */
void CProxyElement_LuleshChare::insert(InitMsg* impl_msg, int onPE)
{ 
    UsrToEnv(impl_msg)->setMsgtype(ArrayEltInitMsg);
   ckInsert((CkArrayMessage *)impl_msg,CkIndex_LuleshChare::idx_LuleshChare_InitMsg(),onPE);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void startTimeStep();
 */
void CProxyElement_LuleshChare::startTimeStep(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_LuleshChare::idx_startTimeStep_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void allReduceDone();
 */
void CProxyElement_LuleshChare::allReduceDone(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_LuleshChare::idx_allReduceDone_void(),0);
}
void CkIndex_LuleshChare::_call_redn_wrapper_allReduceDone_void(void* impl_msg, void* impl_obj_void)
{
  LuleshChare* impl_obj = static_cast<LuleshChare*> (impl_obj_void);
  char* impl_buf = (char*)((CkReductionMsg*)impl_msg)->getData();
Closure_LuleshChare::allReduceDone_3_closure* genClosure = new Closure_LuleshChare::allReduceDone_3_closure();
  genClosure->setRefnum(CkGetRefNum((CkReductionMsg*)impl_msg));
  impl_obj->allReduceDone(genClosure);
  genClosure->deref();
  
}

#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void recvBoundaryData(BoundaryMsg* impl_msg);
 */
void CProxyElement_LuleshChare::recvBoundaryData(BoundaryMsg* impl_msg) 
{
  ckCheck();
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_LuleshChare::idx_recvBoundaryData_BoundaryMsg(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void recvEdgeData(BoundaryMsg* impl_msg);
 */
void CProxyElement_LuleshChare::recvEdgeData(BoundaryMsg* impl_msg) 
{
  ckCheck();
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_LuleshChare::idx_recvEdgeData_BoundaryMsg(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void recvCornerData(BoundaryMsg* impl_msg);
 */
void CProxyElement_LuleshChare::recvCornerData(BoundaryMsg* impl_msg) 
{
  ckCheck();
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_LuleshChare::idx_recvCornerData_BoundaryMsg(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void terminate();
 */
void CProxyElement_LuleshChare::terminate(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_LuleshChare::idx_terminate_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void runSimulation();
 */
void CProxyElement_LuleshChare::runSimulation(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_LuleshChare::idx_runSimulation_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: LuleshChare(CkMigrateMessage* impl_msg);
 */
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: LuleshChare(InitMsg* impl_msg);
 */
CkArrayID CProxy_LuleshChare::ckNew(InitMsg* impl_msg, const CkArrayOptions &opts)
{
  UsrToEnv(impl_msg)->setMsgtype(ArrayEltInitMsg);
  CkArrayID gId = ckCreateArray((CkArrayMessage *)impl_msg, CkIndex_LuleshChare::idx_LuleshChare_InitMsg(), opts);
  return gId;
}
void CProxy_LuleshChare::ckNew(InitMsg* impl_msg, const CkArrayOptions &opts, CkCallback _ck_array_creation_cb)
{
  UsrToEnv(impl_msg)->setMsgtype(ArrayEltInitMsg);
  CkSendAsyncCreateArray(CkIndex_LuleshChare::idx_LuleshChare_InitMsg(), _ck_array_creation_cb, opts, impl_msg);
}
CkArrayID CProxy_LuleshChare::ckNew(InitMsg* impl_msg, const int s1, const int s2, const int s3)
{
  CkArrayOptions opts(s1, s2, s3);
  UsrToEnv(impl_msg)->setMsgtype(ArrayEltInitMsg);
  CkArrayID gId = ckCreateArray((CkArrayMessage *)impl_msg, CkIndex_LuleshChare::idx_LuleshChare_InitMsg(), opts);
  return gId;
}
void CProxy_LuleshChare::ckNew(InitMsg* impl_msg, const int s1, const int s2, const int s3, CkCallback _ck_array_creation_cb)
{
  CkArrayOptions opts(s1, s2, s3);
  UsrToEnv(impl_msg)->setMsgtype(ArrayEltInitMsg);
  CkSendAsyncCreateArray(CkIndex_LuleshChare::idx_LuleshChare_InitMsg(), _ck_array_creation_cb, opts, impl_msg);
}

// Entry point registration function
int CkIndex_LuleshChare::reg_LuleshChare_InitMsg() {
  int epidx = CkRegisterEp("LuleshChare(InitMsg* impl_msg)",
      reinterpret_cast<CkCallFnPtr>(_call_LuleshChare_InitMsg), CMessage_InitMsg::__idx, __idx, 0);
  CkRegisterMessagePupFn(epidx, (CkMessagePupFn)InitMsg::ckDebugPup);
  return epidx;
}

void CkIndex_LuleshChare::_call_LuleshChare_InitMsg(void* impl_msg, void* impl_obj_void)
{
  LuleshChare* impl_obj = static_cast<LuleshChare*>(impl_obj_void);
  new (impl_obj_void) LuleshChare((InitMsg*)impl_msg);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void startTimeStep();
 */
void CProxy_LuleshChare::startTimeStep(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_LuleshChare::idx_startTimeStep_void(),0);
}

// Entry point registration function
int CkIndex_LuleshChare::reg_startTimeStep_void() {
  int epidx = CkRegisterEp("startTimeStep()",
      reinterpret_cast<CkCallFnPtr>(_call_startTimeStep_void), 0, __idx, 0);
  return epidx;
}

void CkIndex_LuleshChare::_call_startTimeStep_void(void* impl_msg, void* impl_obj_void)
{
  LuleshChare* impl_obj = static_cast<LuleshChare*>(impl_obj_void);
  impl_obj->startTimeStep();
  if(UsrToEnv(impl_msg)->isVarSysMsg() == 0)
    CkFreeSysMsg(impl_msg);
}
PUPable_def(SINGLE_ARG(Closure_LuleshChare::startTimeStep_2_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void allReduceDone();
 */
void CProxy_LuleshChare::allReduceDone(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_LuleshChare::idx_allReduceDone_void(),0);
}

// Entry point registration function
int CkIndex_LuleshChare::reg_allReduceDone_void() {
  int epidx = CkRegisterEp("allReduceDone()",
      reinterpret_cast<CkCallFnPtr>(_call_allReduceDone_void), 0, __idx, 0);
  return epidx;
}


// Redn wrapper registration function
int CkIndex_LuleshChare::reg_redn_wrapper_allReduceDone_void() {
  return CkRegisterEp("redn_wrapper_allReduceDone(CkReductionMsg *impl_msg)",
      reinterpret_cast<CkCallFnPtr>(_call_redn_wrapper_allReduceDone_void), CMessage_CkReductionMsg::__idx, __idx, 0);
}

void CkIndex_LuleshChare::_call_allReduceDone_void(void* impl_msg, void* impl_obj_void)
{
  LuleshChare* impl_obj = static_cast<LuleshChare*>(impl_obj_void);
  impl_obj->allReduceDone();
  if(UsrToEnv(impl_msg)->isVarSysMsg() == 0)
    CkFreeSysMsg(impl_msg);
}
PUPable_def(SINGLE_ARG(Closure_LuleshChare::allReduceDone_3_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void recvBoundaryData(BoundaryMsg* impl_msg);
 */
void CProxy_LuleshChare::recvBoundaryData(BoundaryMsg* impl_msg) 
{
  ckCheck();
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_LuleshChare::idx_recvBoundaryData_BoundaryMsg(),0);
}

// Entry point registration function
int CkIndex_LuleshChare::reg_recvBoundaryData_BoundaryMsg() {
  int epidx = CkRegisterEp("recvBoundaryData(BoundaryMsg* impl_msg)",
      reinterpret_cast<CkCallFnPtr>(_call_recvBoundaryData_BoundaryMsg), CMessage_BoundaryMsg::__idx, __idx, 0);
  CkRegisterMessagePupFn(epidx, (CkMessagePupFn)BoundaryMsg::ckDebugPup);
  return epidx;
}

void CkIndex_LuleshChare::_call_recvBoundaryData_BoundaryMsg(void* impl_msg, void* impl_obj_void)
{
  LuleshChare* impl_obj = static_cast<LuleshChare*>(impl_obj_void);
  impl_obj->recvBoundaryData((BoundaryMsg*)impl_msg);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void recvEdgeData(BoundaryMsg* impl_msg);
 */
void CProxy_LuleshChare::recvEdgeData(BoundaryMsg* impl_msg) 
{
  ckCheck();
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_LuleshChare::idx_recvEdgeData_BoundaryMsg(),0);
}

// Entry point registration function
int CkIndex_LuleshChare::reg_recvEdgeData_BoundaryMsg() {
  int epidx = CkRegisterEp("recvEdgeData(BoundaryMsg* impl_msg)",
      reinterpret_cast<CkCallFnPtr>(_call_recvEdgeData_BoundaryMsg), CMessage_BoundaryMsg::__idx, __idx, 0);
  CkRegisterMessagePupFn(epidx, (CkMessagePupFn)BoundaryMsg::ckDebugPup);
  return epidx;
}

void CkIndex_LuleshChare::_call_recvEdgeData_BoundaryMsg(void* impl_msg, void* impl_obj_void)
{
  LuleshChare* impl_obj = static_cast<LuleshChare*>(impl_obj_void);
  impl_obj->recvEdgeData((BoundaryMsg*)impl_msg);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void recvCornerData(BoundaryMsg* impl_msg);
 */
void CProxy_LuleshChare::recvCornerData(BoundaryMsg* impl_msg) 
{
  ckCheck();
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_LuleshChare::idx_recvCornerData_BoundaryMsg(),0);
}

// Entry point registration function
int CkIndex_LuleshChare::reg_recvCornerData_BoundaryMsg() {
  int epidx = CkRegisterEp("recvCornerData(BoundaryMsg* impl_msg)",
      reinterpret_cast<CkCallFnPtr>(_call_recvCornerData_BoundaryMsg), CMessage_BoundaryMsg::__idx, __idx, 0);
  CkRegisterMessagePupFn(epidx, (CkMessagePupFn)BoundaryMsg::ckDebugPup);
  return epidx;
}

void CkIndex_LuleshChare::_call_recvCornerData_BoundaryMsg(void* impl_msg, void* impl_obj_void)
{
  LuleshChare* impl_obj = static_cast<LuleshChare*>(impl_obj_void);
  impl_obj->recvCornerData((BoundaryMsg*)impl_msg);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void terminate();
 */
void CProxy_LuleshChare::terminate(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_LuleshChare::idx_terminate_void(),0);
}

// Entry point registration function
int CkIndex_LuleshChare::reg_terminate_void() {
  int epidx = CkRegisterEp("terminate()",
      reinterpret_cast<CkCallFnPtr>(_call_terminate_void), 0, __idx, 0);
  return epidx;
}

void CkIndex_LuleshChare::_call_terminate_void(void* impl_msg, void* impl_obj_void)
{
  LuleshChare* impl_obj = static_cast<LuleshChare*>(impl_obj_void);
  impl_obj->terminate();
  if(UsrToEnv(impl_msg)->isVarSysMsg() == 0)
    CkFreeSysMsg(impl_msg);
}
PUPable_def(SINGLE_ARG(Closure_LuleshChare::terminate_7_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void runSimulation();
 */
void CProxy_LuleshChare::runSimulation(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_LuleshChare::idx_runSimulation_void(),0);
}

// Entry point registration function
int CkIndex_LuleshChare::reg_runSimulation_void() {
  int epidx = CkRegisterEp("runSimulation()",
      reinterpret_cast<CkCallFnPtr>(_call_runSimulation_void), 0, __idx, 0);
  return epidx;
}

void CkIndex_LuleshChare::_call_runSimulation_void(void* impl_msg, void* impl_obj_void)
{
  LuleshChare* impl_obj = static_cast<LuleshChare*>(impl_obj_void);
  impl_obj->_sdag_fnc_runSimulation();
  if(UsrToEnv(impl_msg)->isVarSysMsg() == 0)
    CkFreeSysMsg(impl_msg);
}
PUPable_def(SINGLE_ARG(Closure_LuleshChare::runSimulation_8_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: LuleshChare(CkMigrateMessage* impl_msg);
 */

// Entry point registration function
int CkIndex_LuleshChare::reg_LuleshChare_CkMigrateMessage() {
  int epidx = CkRegisterEp("LuleshChare(CkMigrateMessage* impl_msg)",
      reinterpret_cast<CkCallFnPtr>(_call_LuleshChare_CkMigrateMessage), 0, __idx, 0);
  return epidx;
}

void CkIndex_LuleshChare::_call_LuleshChare_CkMigrateMessage(void* impl_msg, void* impl_obj_void)
{
  call_migration_constructor<LuleshChare> c = impl_obj_void;
  c((CkMigrateMessage*)impl_msg);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: LuleshChare(InitMsg* impl_msg);
 */
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void startTimeStep();
 */
void CProxySection_LuleshChare::startTimeStep(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_LuleshChare::idx_startTimeStep_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void allReduceDone();
 */
void CProxySection_LuleshChare::allReduceDone(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_LuleshChare::idx_allReduceDone_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void recvBoundaryData(BoundaryMsg* impl_msg);
 */
void CProxySection_LuleshChare::recvBoundaryData(BoundaryMsg* impl_msg) 
{
  ckCheck();
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_LuleshChare::idx_recvBoundaryData_BoundaryMsg(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void recvEdgeData(BoundaryMsg* impl_msg);
 */
void CProxySection_LuleshChare::recvEdgeData(BoundaryMsg* impl_msg) 
{
  ckCheck();
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_LuleshChare::idx_recvEdgeData_BoundaryMsg(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void recvCornerData(BoundaryMsg* impl_msg);
 */
void CProxySection_LuleshChare::recvCornerData(BoundaryMsg* impl_msg) 
{
  ckCheck();
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_LuleshChare::idx_recvCornerData_BoundaryMsg(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void terminate();
 */
void CProxySection_LuleshChare::terminate(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_LuleshChare::idx_terminate_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void runSimulation();
 */
void CProxySection_LuleshChare::runSimulation(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_LuleshChare::idx_runSimulation_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: LuleshChare(CkMigrateMessage* impl_msg);
 */
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void CkIndex_LuleshChare::__register(const char *s, size_t size) {
  __idx = CkRegisterChare(s, size, TypeArray);
  CkRegisterArrayDimensions(__idx, 3);
  CkRegisterBase(__idx, CkIndex_ArrayElement::__idx);
  // REG: LuleshChare(InitMsg* impl_msg);
  idx_LuleshChare_InitMsg();

  // REG: void startTimeStep();
  idx_startTimeStep_void();

  // REG: void allReduceDone();
  idx_allReduceDone_void();
  idx_redn_wrapper_allReduceDone_void();

  // REG: void recvBoundaryData(BoundaryMsg* impl_msg);
  idx_recvBoundaryData_BoundaryMsg();

  // REG: void recvEdgeData(BoundaryMsg* impl_msg);
  idx_recvEdgeData_BoundaryMsg();

  // REG: void recvCornerData(BoundaryMsg* impl_msg);
  idx_recvCornerData_BoundaryMsg();

  // REG: void terminate();
  idx_terminate_void();

  // REG: void runSimulation();
  idx_runSimulation_void();

  // REG: LuleshChare(CkMigrateMessage* impl_msg);
  idx_LuleshChare_CkMigrateMessage();
  CkRegisterMigCtor(__idx, idx_LuleshChare_CkMigrateMessage());

  LuleshChare::__sdag_register(); // Potentially missing LuleshChare_SDAG_CODE in your class definition?
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
void LuleshChare::runSimulation(){
  CkPrintf("Error> Direct call to SDAG entry method \'%s::%s\'!\n", "LuleshChare", "runSimulation()"); 
  CkAbort("Direct SDAG call is not allowed for SDAG entry methods having when constructs. Call such SDAG methods using a proxy"); 
}

#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void LuleshChare::_sdag_fnc_runSimulation() {
  _TRACE_END_EXECUTE(); 
  if (!__dep.get()) _sdag_init();
  _slist_0();
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, _sdagEP, CkMyPe(), 0, &projID, this); 
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void LuleshChare::runSimulation_end() {
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void LuleshChare::_slist_0() {
  _serial_0();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void LuleshChare::_slist_0_end() {
  runSimulation_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void LuleshChare::_serial_0() {
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, (_sdag_idx_LuleshChare_init()), CkMyPe(), 0, &projID, this); 
  { // begin serial block
#line 69 "lulesh.ci"

        iterations = 0;
      
#line 1269 "lulesh.def.h"
  } // end serial block
  _TRACE_END_EXECUTE(); 
  _for_0();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void LuleshChare::_for_0() {
  iterations = 0;
  if ( iterations < maxIterations) {
    _slist_1();
  } else {
    _serial_3();
  }
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void LuleshChare::_for_0_end() {
   iterations++;
  if ( iterations < maxIterations) {
    _slist_1();
  } else {
    _serial_3();
  }
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void LuleshChare::_slist_1() {
  _serial_1();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void LuleshChare::_slist_1_end() {
  _for_0_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void LuleshChare::_serial_1() {
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, (_sdag_idx_LuleshChare_compute()), CkMyPe(), 0, &projID, this); 
  { // begin serial block
#line 74 "lulesh.ci"

          doTimeStep();
        
#line 1324 "lulesh.def.h"
  } // end serial block
  _TRACE_END_EXECUTE(); 
  _when_0();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
SDAG::Continuation* LuleshChare::_when_0() {
  SDAG::Buffer* buf0 = __dep->tryFindMessage(0, false, 0, 0);
  if (buf0) {
    __dep->removeMessage(buf0);
    _serial_2();
    delete buf0;
    return 0;
  } else {
    SDAG::Continuation* c = new SDAG::Continuation(0);
    c->anyEntries.push_back(0);
    __dep->reg(c);
    return c;
  }
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void LuleshChare::_when_0_end() {
  _slist_1_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void LuleshChare::_serial_2() {
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, (_sdag_idx_LuleshChare_continue()), CkMyPe(), 0, &projID, this); 
  { // begin serial block
#line 79 "lulesh.ci"

          // Continue to next iteration
        
#line 1366 "lulesh.def.h"
  } // end serial block
  _TRACE_END_EXECUTE(); 
  _when_0_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void LuleshChare::_serial_3() {
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, (_sdag_idx_LuleshChare_finish()), CkMyPe(), 0, &projID, this); 
  { // begin serial block
#line 84 "lulesh.ci"

        contribute(CkCallback(CkIndex_Main::allDone(), mainProxy));
      
#line 1383 "lulesh.def.h"
  } // end serial block
  _TRACE_END_EXECUTE(); 
  _slist_0_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void LuleshChare::allReduceDone(){
  Closure_LuleshChare::allReduceDone_3_closure* genClosure = new Closure_LuleshChare::allReduceDone_3_closure();
  allReduceDone(genClosure);
  genClosure->deref();
}

#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void LuleshChare::allReduceDone(Closure_LuleshChare::allReduceDone_3_closure* genClosure){
  if (!__dep.get()) _sdag_init();
  __dep->pushBuffer(0, genClosure);
  SDAG::Continuation* c = __dep->tryFindContinuation(0);
  if (c) {
    _TRACE_END_EXECUTE(); 
    _when_0(
    );
    CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
    _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, _sdagEP, CkMyPe(), 0, &projID, this); 
    delete c;
  }
}

#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void LuleshChare::_sdag_init() { // Potentially missing LuleshChare_SDAG_CODE in your class definition?
  __dep.reset(new SDAG::Dependency(1,1));
  __dep->addDepends(0,0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void LuleshChare::__sdag_init() { // Potentially missing LuleshChare_SDAG_CODE in your class definition?
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void LuleshChare::_sdag_pup(PUP::er &p) {  // Potentially missing LuleshChare_SDAG_CODE in your class definition?
  p|__dep;
}
#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void LuleshChare::__sdag_register() { // Potentially missing LuleshChare_SDAG_CODE in your class definition?
  (void)_sdag_idx_LuleshChare_init();
  (void)_sdag_idx_LuleshChare_compute();
  (void)_sdag_idx_LuleshChare_continue();
  (void)_sdag_idx_LuleshChare_finish();
  PUPable_reg(SINGLE_ARG(Closure_LuleshChare::startTimeStep_2_closure));
  PUPable_reg(SINGLE_ARG(Closure_LuleshChare::allReduceDone_3_closure));
  PUPable_reg(SINGLE_ARG(Closure_LuleshChare::terminate_7_closure));
  PUPable_reg(SINGLE_ARG(Closure_LuleshChare::runSimulation_8_closure));
  PUPable_reg(SINGLE_ARG(Closure_LuleshChare::startTimeStep_2_closure));
  PUPable_reg(SINGLE_ARG(Closure_LuleshChare::allReduceDone_3_closure));
  PUPable_reg(SINGLE_ARG(Closure_LuleshChare::terminate_7_closure));
  PUPable_reg(SINGLE_ARG(Closure_LuleshChare::runSimulation_8_closure));
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int LuleshChare::_sdag_idx_LuleshChare_init() { // Potentially missing LuleshChare_SDAG_CODE in your class definition?
  static int epidx = _sdag_reg_LuleshChare_init();
  return epidx;
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int LuleshChare::_sdag_reg_LuleshChare_init() { // Potentially missing LuleshChare_SDAG_CODE in your class definition?
  return CkRegisterEp("LuleshChare_init", NULL, 0, CkIndex_LuleshChare::__idx, 0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int LuleshChare::_sdag_idx_LuleshChare_compute() { // Potentially missing LuleshChare_SDAG_CODE in your class definition?
  static int epidx = _sdag_reg_LuleshChare_compute();
  return epidx;
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int LuleshChare::_sdag_reg_LuleshChare_compute() { // Potentially missing LuleshChare_SDAG_CODE in your class definition?
  return CkRegisterEp("LuleshChare_compute", NULL, 0, CkIndex_LuleshChare::__idx, 0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int LuleshChare::_sdag_idx_LuleshChare_continue() { // Potentially missing LuleshChare_SDAG_CODE in your class definition?
  static int epidx = _sdag_reg_LuleshChare_continue();
  return epidx;
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int LuleshChare::_sdag_reg_LuleshChare_continue() { // Potentially missing LuleshChare_SDAG_CODE in your class definition?
  return CkRegisterEp("LuleshChare_continue", NULL, 0, CkIndex_LuleshChare::__idx, 0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int LuleshChare::_sdag_idx_LuleshChare_finish() { // Potentially missing LuleshChare_SDAG_CODE in your class definition?
  static int epidx = _sdag_reg_LuleshChare_finish();
  return epidx;
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int LuleshChare::_sdag_reg_LuleshChare_finish() { // Potentially missing LuleshChare_SDAG_CODE in your class definition?
  return CkRegisterEp("LuleshChare_finish", NULL, 0, CkIndex_LuleshChare::__idx, 0);
}
#endif /* CK_TEMPLATES_ONLY */



#ifndef CK_TEMPLATES_ONLY
void _registerlulesh(void)
{
  static int _done = 0; if(_done) return; _done = 1;
  CkRegisterReadonly("mainProxy","CProxy_Main",sizeof(mainProxy),(void *) &mainProxy,__xlater_roPup_mainProxy);

  CkRegisterReadonly("luleshArray","CProxy_LuleshChare",sizeof(luleshArray),(void *) &luleshArray,__xlater_roPup_luleshArray);

  CkRegisterReadonly("numElements","int",sizeof(numElements),(void *) &numElements,__xlater_roPup_numElements);

  CkRegisterReadonly("nx","int",sizeof(nx),(void *) &nx,__xlater_roPup_nx);

  CkRegisterReadonly("tp","int",sizeof(tp),(void *) &tp,__xlater_roPup_tp);

  CkRegisterReadonly("numReg","int",sizeof(numReg),(void *) &numReg,__xlater_roPup_numReg);

  CkRegisterReadonly("balance","int",sizeof(balance),(void *) &balance,__xlater_roPup_balance);

  CkRegisterReadonly("cost","int",sizeof(cost),(void *) &cost,__xlater_roPup_cost);

  CkRegisterReadonly("its","int",sizeof(its),(void *) &its,__xlater_roPup_its);

  CkRegisterReadonly("quiet","int",sizeof(quiet),(void *) &quiet,__xlater_roPup_quiet);

  CkRegisterReadonly("showProg","int",sizeof(showProg),(void *) &showProg,__xlater_roPup_showProg);

  CkRegisterReadonly("viz","int",sizeof(viz),(void *) &viz,__xlater_roPup_viz);

  CkRegisterReadonly("numFiles","int",sizeof(numFiles),(void *) &numFiles,__xlater_roPup_numFiles);

  CkRegisterReadonly("stoptime","double",sizeof(stoptime),(void *) &stoptime,__xlater_roPup_stoptime);

  CkRegisterReadonly("dtfixed","double",sizeof(dtfixed),(void *) &dtfixed,__xlater_roPup_dtfixed);

/* REG: message BoundaryMsg{
int msgType;
int faceId;
int numFields;
int dataSize;
double data[];
}
;
*/
CMessage_BoundaryMsg::__register("BoundaryMsg", sizeof(BoundaryMsg),(CkPackFnPtr) BoundaryMsg::pack,(CkUnpackFnPtr) BoundaryMsg::unpack);

/* REG: message ReductionMsg{
double dtcourant;
double dthydro;
double gnewdt;
int elemId;
}
;
*/
CMessage_ReductionMsg::__register("ReductionMsg", sizeof(ReductionMsg),(CkPackFnPtr) ReductionMsg::pack,(CkUnpackFnPtr) ReductionMsg::unpack);

/* REG: message InitMsg{
double einit;
}
;
*/
CMessage_InitMsg::__register("InitMsg", sizeof(InitMsg),(CkPackFnPtr) InitMsg::pack,(CkUnpackFnPtr) InitMsg::unpack);

/* REG: mainchare Main: Chare{
Main(CkArgMsg* impl_msg);
void timeStepComplete();
void reductionComplete(CkReductionMsg* impl_msg);
void allDone();
};
*/
  CkIndex_Main::__register("Main", sizeof(Main));

/* REG: array LuleshChare: ArrayElement{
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
  CkIndex_LuleshChare::__register("LuleshChare", sizeof(LuleshChare));

}
extern "C" void CkRegisterMainModule(void) {
  _registerlulesh();
}
#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
template <>
void CBase_Main::virtual_pup(PUP::er &p) {
    recursive_pup<Main>(dynamic_cast<Main*>(this), p);
}
#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
template <>
void CBase_LuleshChare::virtual_pup(PUP::er &p) {
    recursive_pup<LuleshChare>(dynamic_cast<LuleshChare*>(this), p);
}
#endif /* CK_TEMPLATES_ONLY */
