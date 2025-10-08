



























/* ---------------- method closures -------------- */
#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */


/* ---------------- method closures -------------- */
#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_Domain::startLB_2_closure : public SDAG::Closure {
      

      startLB_2_closure() {
        init();
      }
      startLB_2_closure(CkMigrateMessage*) {
        init();
      }
            void pup(PUP::er& __p) {
        packClosure(__p);
      }
      virtual ~startLB_2_closure() {
      }
      PUPable_decl(SINGLE_ARG(startLB_2_closure));
    };
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_Domain::beginIteration_3_closure : public SDAG::Closure {
      

      beginIteration_3_closure() {
        init();
      }
      beginIteration_3_closure(CkMigrateMessage*) {
        init();
      }
            void pup(PUP::er& __p) {
        packClosure(__p);
      }
      virtual ~beginIteration_3_closure() {
      }
      PUPable_decl(SINGLE_ARG(beginIteration_3_closure));
    };
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_Domain::resumeNodeIteration_4_closure : public SDAG::Closure {
      

      resumeNodeIteration_4_closure() {
        init();
      }
      resumeNodeIteration_4_closure(CkMigrateMessage*) {
        init();
      }
            void pup(PUP::er& __p) {
        packClosure(__p);
      }
      virtual ~resumeNodeIteration_4_closure() {
      }
      PUPable_decl(SINGLE_ARG(resumeNodeIteration_4_closure));
    };
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_Domain::resumeElemIteration_5_closure : public SDAG::Closure {
      

      resumeElemIteration_5_closure() {
        init();
      }
      resumeElemIteration_5_closure(CkMigrateMessage*) {
        init();
      }
            void pup(PUP::er& __p) {
        packClosure(__p);
      }
      virtual ~resumeElemIteration_5_closure() {
      }
      PUPable_decl(SINGLE_ARG(resumeElemIteration_5_closure));
    };
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_Domain::ResumeFromSync_6_closure : public SDAG::Closure {
      

      ResumeFromSync_6_closure() {
        init();
      }
      ResumeFromSync_6_closure(CkMigrateMessage*) {
        init();
      }
            void pup(PUP::er& __p) {
        packClosure(__p);
      }
      virtual ~ResumeFromSync_6_closure() {
      }
      PUPable_decl(SINGLE_ARG(ResumeFromSync_6_closure));
    };
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_Domain::updateTimeIncrement_7_closure : public SDAG::Closure {
            Real_t dt;


      updateTimeIncrement_7_closure() {
        init();
      }
      updateTimeIncrement_7_closure(CkMigrateMessage*) {
        init();
      }
            Real_t & getP0() { return dt;}
      void pup(PUP::er& __p) {
        __p | dt;
        packClosure(__p);
      }
      virtual ~updateTimeIncrement_7_closure() {
      }
      PUPable_decl(SINGLE_ARG(updateTimeIncrement_7_closure));
    };
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_Domain::receiveNodeGhosts_8_closure : public SDAG::Closure {
            int dir;
            int width;
            int height;
            Real_t *ghostData;

      CkMarshallMsg* _impl_marshall;
      char* _impl_buf_in;
      int _impl_buf_size;

      receiveNodeGhosts_8_closure() {
        init();
        _impl_marshall = 0;
        _impl_buf_in = 0;
        _impl_buf_size = 0;
      }
      receiveNodeGhosts_8_closure(CkMigrateMessage*) {
        init();
        _impl_marshall = 0;
        _impl_buf_in = 0;
        _impl_buf_size = 0;
      }
            int & getP0() { return dir;}
            int & getP1() { return width;}
            int & getP2() { return height;}
            Real_t *& getP3() { return ghostData;}
      void pup(PUP::er& __p) {
        __p | dir;
        __p | width;
        __p | height;
        packClosure(__p);
        __p | _impl_buf_size;
        bool hasMsg = (_impl_marshall != 0); __p | hasMsg;
        if (hasMsg) CkPupMessage(__p, (void**)&_impl_marshall);
        else PUParray(__p, _impl_buf_in, _impl_buf_size);
        if (__p.isUnpacking()) {
          char *impl_buf = _impl_marshall ? _impl_marshall->msgBuf : _impl_buf_in;
          PUP::fromMem implP(impl_buf);
  PUP::detail::TemporaryObjectHolder<int> dir;
  implP|dir;
  PUP::detail::TemporaryObjectHolder<int> width;
  implP|width;
  PUP::detail::TemporaryObjectHolder<int> height;
  implP|height;
  int impl_off_ghostData, impl_cnt_ghostData;
  implP|impl_off_ghostData;
  implP|impl_cnt_ghostData;
          impl_buf+=CK_ALIGN(implP.size(),16);
          ghostData = (Real_t *)(impl_buf+impl_off_ghostData);
        }
      }
      virtual ~receiveNodeGhosts_8_closure() {
        if (_impl_marshall) CmiFree(UsrToEnv(_impl_marshall));
      }
      PUPable_decl(SINGLE_ARG(receiveNodeGhosts_8_closure));
    };
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_Domain::receiveElemGhosts_9_closure : public SDAG::Closure {
            int dir;
            int width;
            int height;
            Real_t *ghostData;

      CkMarshallMsg* _impl_marshall;
      char* _impl_buf_in;
      int _impl_buf_size;

      receiveElemGhosts_9_closure() {
        init();
        _impl_marshall = 0;
        _impl_buf_in = 0;
        _impl_buf_size = 0;
      }
      receiveElemGhosts_9_closure(CkMigrateMessage*) {
        init();
        _impl_marshall = 0;
        _impl_buf_in = 0;
        _impl_buf_size = 0;
      }
            int & getP0() { return dir;}
            int & getP1() { return width;}
            int & getP2() { return height;}
            Real_t *& getP3() { return ghostData;}
      void pup(PUP::er& __p) {
        __p | dir;
        __p | width;
        __p | height;
        packClosure(__p);
        __p | _impl_buf_size;
        bool hasMsg = (_impl_marshall != 0); __p | hasMsg;
        if (hasMsg) CkPupMessage(__p, (void**)&_impl_marshall);
        else PUParray(__p, _impl_buf_in, _impl_buf_size);
        if (__p.isUnpacking()) {
          char *impl_buf = _impl_marshall ? _impl_marshall->msgBuf : _impl_buf_in;
          PUP::fromMem implP(impl_buf);
  PUP::detail::TemporaryObjectHolder<int> dir;
  implP|dir;
  PUP::detail::TemporaryObjectHolder<int> width;
  implP|width;
  PUP::detail::TemporaryObjectHolder<int> height;
  implP|height;
  int impl_off_ghostData, impl_cnt_ghostData;
  implP|impl_off_ghostData;
  implP|impl_cnt_ghostData;
          impl_buf+=CK_ALIGN(implP.size(),16);
          ghostData = (Real_t *)(impl_buf+impl_off_ghostData);
        }
      }
      virtual ~receiveElemGhosts_9_closure() {
        if (_impl_marshall) CmiFree(UsrToEnv(_impl_marshall));
      }
      PUPable_decl(SINGLE_ARG(receiveElemGhosts_9_closure));
    };
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_Domain::receiveNodalMass_10_closure : public SDAG::Closure {
            int dir;
            int width;
            int height;
            Real_t *ghostData;

      CkMarshallMsg* _impl_marshall;
      char* _impl_buf_in;
      int _impl_buf_size;

      receiveNodalMass_10_closure() {
        init();
        _impl_marshall = 0;
        _impl_buf_in = 0;
        _impl_buf_size = 0;
      }
      receiveNodalMass_10_closure(CkMigrateMessage*) {
        init();
        _impl_marshall = 0;
        _impl_buf_in = 0;
        _impl_buf_size = 0;
      }
            int & getP0() { return dir;}
            int & getP1() { return width;}
            int & getP2() { return height;}
            Real_t *& getP3() { return ghostData;}
      void pup(PUP::er& __p) {
        __p | dir;
        __p | width;
        __p | height;
        packClosure(__p);
        __p | _impl_buf_size;
        bool hasMsg = (_impl_marshall != 0); __p | hasMsg;
        if (hasMsg) CkPupMessage(__p, (void**)&_impl_marshall);
        else PUParray(__p, _impl_buf_in, _impl_buf_size);
        if (__p.isUnpacking()) {
          char *impl_buf = _impl_marshall ? _impl_marshall->msgBuf : _impl_buf_in;
          PUP::fromMem implP(impl_buf);
  PUP::detail::TemporaryObjectHolder<int> dir;
  implP|dir;
  PUP::detail::TemporaryObjectHolder<int> width;
  implP|width;
  PUP::detail::TemporaryObjectHolder<int> height;
  implP|height;
  int impl_off_ghostData, impl_cnt_ghostData;
  implP|impl_off_ghostData;
  implP|impl_cnt_ghostData;
          impl_buf+=CK_ALIGN(implP.size(),16);
          ghostData = (Real_t *)(impl_buf+impl_off_ghostData);
        }
      }
      virtual ~receiveNodalMass_10_closure() {
        if (_impl_marshall) CmiFree(UsrToEnv(_impl_marshall));
      }
      PUPable_decl(SINGLE_ARG(receiveNodalMass_10_closure));
    };
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_Domain::printEnergy_11_closure : public SDAG::Closure {
      

      printEnergy_11_closure() {
        init();
      }
      printEnergy_11_closure(CkMigrateMessage*) {
        init();
      }
            void pup(PUP::er& __p) {
        packClosure(__p);
      }
      virtual ~printEnergy_11_closure() {
      }
      PUPable_decl(SINGLE_ARG(printEnergy_11_closure));
    };
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY

    struct Closure_Domain::run_12_closure : public SDAG::Closure {
      

      run_12_closure() {
        init();
      }
      run_12_closure(CkMigrateMessage*) {
        init();
      }
            void pup(PUP::er& __p) {
        packClosure(__p);
      }
      virtual ~run_12_closure() {
      }
      PUPable_decl(SINGLE_ARG(run_12_closure));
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

/* DEFS: readonly int elemDimX;
 */
extern int elemDimX;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_elemDimX(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|elemDimX;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int elemDimY;
 */
extern int elemDimY;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_elemDimY(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|elemDimY;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int elemDimZ;
 */
extern int elemDimZ;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_elemDimZ(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|elemDimZ;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int blockDimX;
 */
extern int blockDimX;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_blockDimX(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|blockDimX;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int blockDimY;
 */
extern int blockDimY;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_blockDimY(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|blockDimY;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int blockDimZ;
 */
extern int blockDimZ;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_blockDimZ(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|blockDimZ;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int ghostDimX;
 */
extern int ghostDimX;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_ghostDimX(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|ghostDimX;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int ghostDimY;
 */
extern int ghostDimY;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_ghostDimY(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|ghostDimY;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int ghostDimZ;
 */
extern int ghostDimZ;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_ghostDimZ(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|ghostDimZ;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int chareDimX;
 */
extern int chareDimX;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_chareDimX(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|chareDimX;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int chareDimY;
 */
extern int chareDimY;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_chareDimY(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|chareDimY;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int chareDimZ;
 */
extern int chareDimZ;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_chareDimZ(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|chareDimZ;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly double charesPerPE;
 */
extern double charesPerPE;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_charesPerPE(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|charesPerPE;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int numElems;
 */
extern int numElems;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_numElems(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|numElems;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int numNodes;
 */
extern int numNodes;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_numNodes(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|numNodes;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int ghostElems;
 */
extern int ghostElems;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_ghostElems(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|ghostElems;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int frontOffset;
 */
extern int frontOffset;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_frontOffset(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|frontOffset;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int backOffset;
 */
extern int backOffset;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_backOffset(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|backOffset;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int rightOffset;
 */
extern int rightOffset;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_rightOffset(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|rightOffset;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int leftOffset;
 */
extern int leftOffset;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_leftOffset(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|leftOffset;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int upOffset;
 */
extern int upOffset;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_upOffset(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|upOffset;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int downOffset;
 */
extern int downOffset;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_downOffset(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|downOffset;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly Real_t stopTime;
 */
extern Real_t stopTime;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_stopTime(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|stopTime;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int lbFrequency;
 */
extern int lbFrequency;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_lbFrequency(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|lbFrequency;
}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: readonly int cpFrequency;
 */
extern int cpFrequency;
#ifndef CK_TEMPLATES_ONLY
extern "C" void __xlater_roPup_cpFrequency(void *_impl_pup_er) {
  PUP::er &_impl_p=*(PUP::er *)_impl_pup_er;
  _impl_p|cpFrequency;
}
#endif /* CK_TEMPLATES_ONLY */



/* DEFS: mainchare Main: Chare{
Main(CkArgMsg* impl_msg);
void averageTimeCheckin(CkReductionMsg* impl_msg);
void initCheckin(CkReductionMsg* impl_msg);
Main(CkMigrateMessage* impl_msg);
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
/* DEFS: void averageTimeCheckin(CkReductionMsg* impl_msg);
 */
void CProxy_Main::averageTimeCheckin(CkReductionMsg* impl_msg)
{
  ckCheck();
  if (ckIsDelegated()) {
    int destPE=CkChareMsgPrep(CkIndex_Main::idx_averageTimeCheckin_CkReductionMsg(), impl_msg, &ckGetChareID());
    if (destPE!=-1) ckDelegatedTo()->ChareSend(ckDelegatedPtr(),CkIndex_Main::idx_averageTimeCheckin_CkReductionMsg(), impl_msg, &ckGetChareID(),destPE);
  } else {
    CkSendMsg(CkIndex_Main::idx_averageTimeCheckin_CkReductionMsg(), impl_msg, &ckGetChareID(),0);
  }
}

// Entry point registration function
int CkIndex_Main::reg_averageTimeCheckin_CkReductionMsg() {
  int epidx = CkRegisterEp("averageTimeCheckin(CkReductionMsg* impl_msg)",
      reinterpret_cast<CkCallFnPtr>(_call_averageTimeCheckin_CkReductionMsg), CMessage_CkReductionMsg::__idx, __idx, 0);
  CkRegisterMessagePupFn(epidx, (CkMessagePupFn)CkReductionMsg::ckDebugPup);
  return epidx;
}

void CkIndex_Main::_call_averageTimeCheckin_CkReductionMsg(void* impl_msg, void* impl_obj_void)
{
  Main* impl_obj = static_cast<Main*>(impl_obj_void);
  impl_obj->averageTimeCheckin((CkReductionMsg*)impl_msg);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void initCheckin(CkReductionMsg* impl_msg);
 */
void CProxy_Main::initCheckin(CkReductionMsg* impl_msg)
{
  ckCheck();
  if (ckIsDelegated()) {
    int destPE=CkChareMsgPrep(CkIndex_Main::idx_initCheckin_CkReductionMsg(), impl_msg, &ckGetChareID());
    if (destPE!=-1) ckDelegatedTo()->ChareSend(ckDelegatedPtr(),CkIndex_Main::idx_initCheckin_CkReductionMsg(), impl_msg, &ckGetChareID(),destPE);
  } else {
    CkSendMsg(CkIndex_Main::idx_initCheckin_CkReductionMsg(), impl_msg, &ckGetChareID(),0);
  }
}

// Entry point registration function
int CkIndex_Main::reg_initCheckin_CkReductionMsg() {
  int epidx = CkRegisterEp("initCheckin(CkReductionMsg* impl_msg)",
      reinterpret_cast<CkCallFnPtr>(_call_initCheckin_CkReductionMsg), CMessage_CkReductionMsg::__idx, __idx, 0);
  CkRegisterMessagePupFn(epidx, (CkMessagePupFn)CkReductionMsg::ckDebugPup);
  return epidx;
}

void CkIndex_Main::_call_initCheckin_CkReductionMsg(void* impl_msg, void* impl_obj_void)
{
  Main* impl_obj = static_cast<Main*>(impl_obj_void);
  impl_obj->initCheckin((CkReductionMsg*)impl_msg);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: Main(CkMigrateMessage* impl_msg);
 */

// Entry point registration function
int CkIndex_Main::reg_Main_CkMigrateMessage() {
  int epidx = CkRegisterEp("Main(CkMigrateMessage* impl_msg)",
      reinterpret_cast<CkCallFnPtr>(_call_Main_CkMigrateMessage), 0, __idx, 0);
  return epidx;
}

void CkIndex_Main::_call_Main_CkMigrateMessage(void* impl_msg, void* impl_obj_void)
{
  new (impl_obj_void) Main((CkMigrateMessage*)impl_msg);
}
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

  // REG: void averageTimeCheckin(CkReductionMsg* impl_msg);
  idx_averageTimeCheckin_CkReductionMsg();

  // REG: void initCheckin(CkReductionMsg* impl_msg);
  idx_initCheckin_CkReductionMsg();

  // REG: Main(CkMigrateMessage* impl_msg);
  idx_Main_CkMigrateMessage();
  CkRegisterMigCtor(__idx, idx_Main_CkMigrateMessage());

}
#endif /* CK_TEMPLATES_ONLY */

/* DEFS: array Domain: ArrayElement{
Domain();
void startLB();
void beginIteration();
void resumeNodeIteration();
void resumeElemIteration();
void ResumeFromSync();
void updateTimeIncrement(const Real_t &dt);
void receiveNodeGhosts(int dir, int width, int height, const Real_t *ghostData);
void receiveElemGhosts(int dir, int width, int height, const Real_t *ghostData);
void receiveNodalMass(int dir, int width, int height, const Real_t *ghostData);
void printEnergy();
void run();
Domain(CkMigrateMessage* impl_msg);
};
 */
#ifndef CK_TEMPLATES_ONLY
 int CkIndex_Domain::__idx=0;
#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void CProxySection_Domain::contribute(CkSectionInfo &sid, int userData, int fragSize)
{
   CkArray *ckarr = CProxy_CkArray(sid.get_aid()).ckLocalBranch();
   CkMulticastMgr *mCastGrp = CProxy_CkMulticastMgr(ckarr->getmCastMgr()).ckLocalBranch();
   mCastGrp->contribute(sid, userData, fragSize);
}

void CProxySection_Domain::contribute(int dataSize,void *data,CkReduction::reducerType type, CkSectionInfo &sid, int userData, int fragSize)
{
   CkArray *ckarr = CProxy_CkArray(sid.get_aid()).ckLocalBranch();
   CkMulticastMgr *mCastGrp = CProxy_CkMulticastMgr(ckarr->getmCastMgr()).ckLocalBranch();
   mCastGrp->contribute(dataSize, data, type, sid, userData, fragSize);
}

template <typename T>
void CProxySection_Domain::contribute(std::vector<T> &data, CkReduction::reducerType type, CkSectionInfo &sid, int userData, int fragSize)
{
   CkArray *ckarr = CProxy_CkArray(sid.get_aid()).ckLocalBranch();
   CkMulticastMgr *mCastGrp = CProxy_CkMulticastMgr(ckarr->getmCastMgr()).ckLocalBranch();
   mCastGrp->contribute(data, type, sid, userData, fragSize);
}

void CProxySection_Domain::contribute(CkSectionInfo &sid, const CkCallback &cb, int userData, int fragSize)
{
   CkArray *ckarr = CProxy_CkArray(sid.get_aid()).ckLocalBranch();
   CkMulticastMgr *mCastGrp = CProxy_CkMulticastMgr(ckarr->getmCastMgr()).ckLocalBranch();
   mCastGrp->contribute(sid, cb, userData, fragSize);
}

void CProxySection_Domain::contribute(int dataSize,void *data,CkReduction::reducerType type, CkSectionInfo &sid, const CkCallback &cb, int userData, int fragSize)
{
   CkArray *ckarr = CProxy_CkArray(sid.get_aid()).ckLocalBranch();
   CkMulticastMgr *mCastGrp = CProxy_CkMulticastMgr(ckarr->getmCastMgr()).ckLocalBranch();
   mCastGrp->contribute(dataSize, data, type, sid, cb, userData, fragSize);
}

template <typename T>
void CProxySection_Domain::contribute(std::vector<T> &data, CkReduction::reducerType type, CkSectionInfo &sid, const CkCallback &cb, int userData, int fragSize)
{
   CkArray *ckarr = CProxy_CkArray(sid.get_aid()).ckLocalBranch();
   CkMulticastMgr *mCastGrp = CProxy_CkMulticastMgr(ckarr->getmCastMgr()).ckLocalBranch();
   mCastGrp->contribute(data, type, sid, cb, userData, fragSize);
}

#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
/* DEFS: Domain();
 */
void CProxyElement_Domain::insert(int onPE, const CkEntryOptions *impl_e_opts)
{ 
   void *impl_msg = CkAllocSysMsg(impl_e_opts);
   UsrToEnv(impl_msg)->setMsgtype(ArrayEltInitMsg);
   ckInsert((CkArrayMessage *)impl_msg,CkIndex_Domain::idx_Domain_void(),onPE);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void startLB();
 */
void CProxyElement_Domain::startLB(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_startLB_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void beginIteration();
 */
void CProxyElement_Domain::beginIteration(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_beginIteration_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void resumeNodeIteration();
 */
void CProxyElement_Domain::resumeNodeIteration(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_resumeNodeIteration_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void resumeElemIteration();
 */
void CProxyElement_Domain::resumeElemIteration(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_resumeElemIteration_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void ResumeFromSync();
 */
void CProxyElement_Domain::ResumeFromSync(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_ResumeFromSync_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void updateTimeIncrement(const Real_t &dt);
 */
void CProxyElement_Domain::updateTimeIncrement(const Real_t &dt, const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  //Marshall: const Real_t &dt
  int impl_off=0;
  { //Find the size of the PUP'd data
    PUP::sizer implP;
    //Have to cast away const-ness to get pup routine
    implP|(typename std::remove_cv<typename std::remove_reference<Real_t>::type>::type &)dt;
    impl_off+=implP.size();
  }
  CkMarshallMsg *impl_msg=CkAllocateMarshallMsg(impl_off,impl_e_opts);
  { //Copy over the PUP'd data
    PUP::toMem implP((void *)impl_msg->msgBuf);
    //Have to cast away const-ness to get pup routine
    implP|(typename std::remove_cv<typename std::remove_reference<Real_t>::type>::type &)dt;
  }
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_updateTimeIncrement_marshall7(),0);
}
void CkIndex_Domain::_call_redn_wrapper_updateTimeIncrement_marshall7(void* impl_msg, void* impl_obj_void)
{
  Domain* impl_obj = static_cast<Domain*> (impl_obj_void);
  char* impl_buf = (char*)((CkReductionMsg*)impl_msg)->getData();
Closure_Domain::updateTimeIncrement_7_closure* genClosure = new Closure_Domain::updateTimeIncrement_7_closure();
  /*Unmarshall pup'd fields: const Real_t &dt*/
  PUP::fromMem implP(impl_buf);
  /* non two-param case */
  implP|genClosure->dt;
  impl_buf+=CK_ALIGN(implP.size(),16);
  /*Unmarshall arrays:*/
  genClosure->setRefnum(CkGetRefNum((CkReductionMsg*)impl_msg));
  impl_obj->updateTimeIncrement(genClosure);
  genClosure->deref();
  
}

#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void receiveNodeGhosts(int dir, int width, int height, const Real_t *ghostData);
 */
void CProxyElement_Domain::receiveNodeGhosts(int dir, int width, int height, const Real_t *ghostData, const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  //Marshall: int dir, int width, int height, const Real_t *ghostData
  int impl_off=0;
  int impl_arrstart=0;
  int impl_off_ghostData, impl_cnt_ghostData;
  impl_off_ghostData=impl_off=CK_ALIGN(impl_off,sizeof(Real_t));
  impl_off+=(impl_cnt_ghostData=sizeof(Real_t)*(width*height*3));
  { //Find the size of the PUP'd data
    PUP::sizer implP;
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
    impl_arrstart=CK_ALIGN(implP.size(),16);
    impl_off+=impl_arrstart;
  }
  CkMarshallMsg *impl_msg=CkAllocateMarshallMsg(impl_off,impl_e_opts);
  { //Copy over the PUP'd data
    PUP::toMem implP((void *)impl_msg->msgBuf);
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
  }
  char *impl_buf=impl_msg->msgBuf+impl_arrstart;
  memcpy(impl_buf+impl_off_ghostData,ghostData,impl_cnt_ghostData);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_receiveNodeGhosts_marshall8(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void receiveElemGhosts(int dir, int width, int height, const Real_t *ghostData);
 */
void CProxyElement_Domain::receiveElemGhosts(int dir, int width, int height, const Real_t *ghostData, const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  //Marshall: int dir, int width, int height, const Real_t *ghostData
  int impl_off=0;
  int impl_arrstart=0;
  int impl_off_ghostData, impl_cnt_ghostData;
  impl_off_ghostData=impl_off=CK_ALIGN(impl_off,sizeof(Real_t));
  impl_off+=(impl_cnt_ghostData=sizeof(Real_t)*(width*height*3));
  { //Find the size of the PUP'd data
    PUP::sizer implP;
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
    impl_arrstart=CK_ALIGN(implP.size(),16);
    impl_off+=impl_arrstart;
  }
  CkMarshallMsg *impl_msg=CkAllocateMarshallMsg(impl_off,impl_e_opts);
  { //Copy over the PUP'd data
    PUP::toMem implP((void *)impl_msg->msgBuf);
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
  }
  char *impl_buf=impl_msg->msgBuf+impl_arrstart;
  memcpy(impl_buf+impl_off_ghostData,ghostData,impl_cnt_ghostData);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_receiveElemGhosts_marshall9(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void receiveNodalMass(int dir, int width, int height, const Real_t *ghostData);
 */
void CProxyElement_Domain::receiveNodalMass(int dir, int width, int height, const Real_t *ghostData, const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  //Marshall: int dir, int width, int height, const Real_t *ghostData
  int impl_off=0;
  int impl_arrstart=0;
  int impl_off_ghostData, impl_cnt_ghostData;
  impl_off_ghostData=impl_off=CK_ALIGN(impl_off,sizeof(Real_t));
  impl_off+=(impl_cnt_ghostData=sizeof(Real_t)*(width*height));
  { //Find the size of the PUP'd data
    PUP::sizer implP;
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
    impl_arrstart=CK_ALIGN(implP.size(),16);
    impl_off+=impl_arrstart;
  }
  CkMarshallMsg *impl_msg=CkAllocateMarshallMsg(impl_off,impl_e_opts);
  { //Copy over the PUP'd data
    PUP::toMem implP((void *)impl_msg->msgBuf);
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
  }
  char *impl_buf=impl_msg->msgBuf+impl_arrstart;
  memcpy(impl_buf+impl_off_ghostData,ghostData,impl_cnt_ghostData);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_receiveNodalMass_marshall10(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void printEnergy();
 */
void CProxyElement_Domain::printEnergy(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_printEnergy_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void run();
 */
void CProxyElement_Domain::run(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_run_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: Domain(CkMigrateMessage* impl_msg);
 */
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: Domain();
 */
CkArrayID CProxy_Domain::ckNew(const CkArrayOptions &opts, const CkEntryOptions *impl_e_opts)
{
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ArrayEltInitMsg);
  CkArrayID gId = ckCreateArray((CkArrayMessage *)impl_msg, CkIndex_Domain::idx_Domain_void(), opts);
  return gId;
}
void CProxy_Domain::ckNew(const CkArrayOptions &opts, CkCallback _ck_array_creation_cb, const CkEntryOptions *impl_e_opts)
{
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ArrayEltInitMsg);
  CkSendAsyncCreateArray(CkIndex_Domain::idx_Domain_void(), _ck_array_creation_cb, opts, impl_msg);
}
CkArrayID CProxy_Domain::ckNew(const int s1, const int s2, const int s3, const CkEntryOptions *impl_e_opts)
{
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  CkArrayOptions opts(s1, s2, s3);
  UsrToEnv(impl_msg)->setMsgtype(ArrayEltInitMsg);
  CkArrayID gId = ckCreateArray((CkArrayMessage *)impl_msg, CkIndex_Domain::idx_Domain_void(), opts);
  return gId;
}
void CProxy_Domain::ckNew(const int s1, const int s2, const int s3, CkCallback _ck_array_creation_cb, const CkEntryOptions *impl_e_opts)
{
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  CkArrayOptions opts(s1, s2, s3);
  UsrToEnv(impl_msg)->setMsgtype(ArrayEltInitMsg);
  CkSendAsyncCreateArray(CkIndex_Domain::idx_Domain_void(), _ck_array_creation_cb, opts, impl_msg);
}

// Entry point registration function
int CkIndex_Domain::reg_Domain_void() {
  int epidx = CkRegisterEp("Domain()",
      reinterpret_cast<CkCallFnPtr>(_call_Domain_void), 0, __idx, 0);
  return epidx;
}

void CkIndex_Domain::_call_Domain_void(void* impl_msg, void* impl_obj_void)
{
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  new (impl_obj_void) Domain();
  if(UsrToEnv(impl_msg)->isVarSysMsg() == 0)
    CkFreeSysMsg(impl_msg);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void startLB();
 */
void CProxy_Domain::startLB(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_Domain::idx_startLB_void(),0);
}

// Entry point registration function
int CkIndex_Domain::reg_startLB_void() {
  int epidx = CkRegisterEp("startLB()",
      reinterpret_cast<CkCallFnPtr>(_call_startLB_void), 0, __idx, 0);
  return epidx;
}

void CkIndex_Domain::_call_startLB_void(void* impl_msg, void* impl_obj_void)
{
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  impl_obj->startLB();
  if(UsrToEnv(impl_msg)->isVarSysMsg() == 0)
    CkFreeSysMsg(impl_msg);
}
PUPable_def(SINGLE_ARG(Closure_Domain::startLB_2_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void beginIteration();
 */
void CProxy_Domain::beginIteration(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_Domain::idx_beginIteration_void(),0);
}

// Entry point registration function
int CkIndex_Domain::reg_beginIteration_void() {
  int epidx = CkRegisterEp("beginIteration()",
      reinterpret_cast<CkCallFnPtr>(_call_beginIteration_void), 0, __idx, 0);
  return epidx;
}

void CkIndex_Domain::_call_beginIteration_void(void* impl_msg, void* impl_obj_void)
{
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  impl_obj->beginIteration();
  if(UsrToEnv(impl_msg)->isVarSysMsg() == 0)
    CkFreeSysMsg(impl_msg);
}
PUPable_def(SINGLE_ARG(Closure_Domain::beginIteration_3_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void resumeNodeIteration();
 */
void CProxy_Domain::resumeNodeIteration(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_Domain::idx_resumeNodeIteration_void(),0);
}

// Entry point registration function
int CkIndex_Domain::reg_resumeNodeIteration_void() {
  int epidx = CkRegisterEp("resumeNodeIteration()",
      reinterpret_cast<CkCallFnPtr>(_call_resumeNodeIteration_void), 0, __idx, 0);
  return epidx;
}

void CkIndex_Domain::_call_resumeNodeIteration_void(void* impl_msg, void* impl_obj_void)
{
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  impl_obj->resumeNodeIteration();
  if(UsrToEnv(impl_msg)->isVarSysMsg() == 0)
    CkFreeSysMsg(impl_msg);
}
PUPable_def(SINGLE_ARG(Closure_Domain::resumeNodeIteration_4_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void resumeElemIteration();
 */
void CProxy_Domain::resumeElemIteration(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_Domain::idx_resumeElemIteration_void(),0);
}

// Entry point registration function
int CkIndex_Domain::reg_resumeElemIteration_void() {
  int epidx = CkRegisterEp("resumeElemIteration()",
      reinterpret_cast<CkCallFnPtr>(_call_resumeElemIteration_void), 0, __idx, 0);
  return epidx;
}

void CkIndex_Domain::_call_resumeElemIteration_void(void* impl_msg, void* impl_obj_void)
{
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  impl_obj->resumeElemIteration();
  if(UsrToEnv(impl_msg)->isVarSysMsg() == 0)
    CkFreeSysMsg(impl_msg);
}
PUPable_def(SINGLE_ARG(Closure_Domain::resumeElemIteration_5_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void ResumeFromSync();
 */
void CProxy_Domain::ResumeFromSync(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_Domain::idx_ResumeFromSync_void(),0);
}

// Entry point registration function
int CkIndex_Domain::reg_ResumeFromSync_void() {
  int epidx = CkRegisterEp("ResumeFromSync()",
      reinterpret_cast<CkCallFnPtr>(_call_ResumeFromSync_void), 0, __idx, 0);
  return epidx;
}

void CkIndex_Domain::_call_ResumeFromSync_void(void* impl_msg, void* impl_obj_void)
{
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  impl_obj->ResumeFromSync();
  if(UsrToEnv(impl_msg)->isVarSysMsg() == 0)
    CkFreeSysMsg(impl_msg);
}
PUPable_def(SINGLE_ARG(Closure_Domain::ResumeFromSync_6_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void updateTimeIncrement(const Real_t &dt);
 */
void CProxy_Domain::updateTimeIncrement(const Real_t &dt, const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  //Marshall: const Real_t &dt
  int impl_off=0;
  { //Find the size of the PUP'd data
    PUP::sizer implP;
    //Have to cast away const-ness to get pup routine
    implP|(typename std::remove_cv<typename std::remove_reference<Real_t>::type>::type &)dt;
    impl_off+=implP.size();
  }
  CkMarshallMsg *impl_msg=CkAllocateMarshallMsg(impl_off,impl_e_opts);
  { //Copy over the PUP'd data
    PUP::toMem implP((void *)impl_msg->msgBuf);
    //Have to cast away const-ness to get pup routine
    implP|(typename std::remove_cv<typename std::remove_reference<Real_t>::type>::type &)dt;
  }
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_Domain::idx_updateTimeIncrement_marshall7(),0);
}

// Entry point registration function
int CkIndex_Domain::reg_updateTimeIncrement_marshall7() {
  int epidx = CkRegisterEp("updateTimeIncrement(const Real_t &dt)",
      reinterpret_cast<CkCallFnPtr>(_call_updateTimeIncrement_marshall7), CkMarshallMsg::__idx, __idx, 0+CK_EP_NOKEEP);
  CkRegisterMarshallUnpackFn(epidx, _callmarshall_updateTimeIncrement_marshall7);
  CkRegisterMessagePupFn(epidx, _marshallmessagepup_updateTimeIncrement_marshall7);

  return epidx;
}


// Redn wrapper registration function
int CkIndex_Domain::reg_redn_wrapper_updateTimeIncrement_marshall7() {
  return CkRegisterEp("redn_wrapper_updateTimeIncrement(CkReductionMsg *impl_msg)",
      reinterpret_cast<CkCallFnPtr>(_call_redn_wrapper_updateTimeIncrement_marshall7), CkMarshallMsg::__idx, __idx, 0);
}

void CkIndex_Domain::_call_updateTimeIncrement_marshall7(void* impl_msg, void* impl_obj_void)
{
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  CkMarshallMsg *impl_msg_typed=(CkMarshallMsg *)impl_msg;
  char *impl_buf=impl_msg_typed->msgBuf;
  envelope *env = UsrToEnv(impl_msg_typed);
  PUP::fromMem implP(impl_buf);
  Closure_Domain::updateTimeIncrement_7_closure* genClosure = new Closure_Domain::updateTimeIncrement_7_closure();
  implP|genClosure->dt;
  impl_buf+=CK_ALIGN(implP.size(),16);
  impl_obj->updateTimeIncrement(genClosure);
  genClosure->deref();
}
int CkIndex_Domain::_callmarshall_updateTimeIncrement_marshall7(char* impl_buf, void* impl_obj_void) {
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  envelope *env = UsrToEnv(impl_buf);
  PUP::fromMem implP(impl_buf);
  Closure_Domain::updateTimeIncrement_7_closure* genClosure = new Closure_Domain::updateTimeIncrement_7_closure();
  implP|genClosure->dt;
  impl_buf+=CK_ALIGN(implP.size(),16);
  impl_obj->updateTimeIncrement(genClosure);
  genClosure->deref();
  return implP.size();
}
void CkIndex_Domain::_marshallmessagepup_updateTimeIncrement_marshall7(PUP::er &implDestP,void *impl_msg) {
  CkMarshallMsg *impl_msg_typed=(CkMarshallMsg *)impl_msg;
  char *impl_buf=impl_msg_typed->msgBuf;
  envelope *env = UsrToEnv(impl_msg_typed);
  /*Unmarshall pup'd fields: const Real_t &dt*/
  PUP::fromMem implP(impl_buf);
  PUP::detail::TemporaryObjectHolder<Real_t> dt;
  implP|dt;
  impl_buf+=CK_ALIGN(implP.size(),16);
  /*Unmarshall arrays:*/
  if (implDestP.hasComments()) implDestP.comment("dt");
  implDestP|dt;
}
PUPable_def(SINGLE_ARG(Closure_Domain::updateTimeIncrement_7_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void receiveNodeGhosts(int dir, int width, int height, const Real_t *ghostData);
 */
void CProxy_Domain::receiveNodeGhosts(int dir, int width, int height, const Real_t *ghostData, const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  //Marshall: int dir, int width, int height, const Real_t *ghostData
  int impl_off=0;
  int impl_arrstart=0;
  int impl_off_ghostData, impl_cnt_ghostData;
  impl_off_ghostData=impl_off=CK_ALIGN(impl_off,sizeof(Real_t));
  impl_off+=(impl_cnt_ghostData=sizeof(Real_t)*(width*height*3));
  { //Find the size of the PUP'd data
    PUP::sizer implP;
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
    impl_arrstart=CK_ALIGN(implP.size(),16);
    impl_off+=impl_arrstart;
  }
  CkMarshallMsg *impl_msg=CkAllocateMarshallMsg(impl_off,impl_e_opts);
  { //Copy over the PUP'd data
    PUP::toMem implP((void *)impl_msg->msgBuf);
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
  }
  char *impl_buf=impl_msg->msgBuf+impl_arrstart;
  memcpy(impl_buf+impl_off_ghostData,ghostData,impl_cnt_ghostData);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_Domain::idx_receiveNodeGhosts_marshall8(),0);
}

// Entry point registration function
int CkIndex_Domain::reg_receiveNodeGhosts_marshall8() {
  int epidx = CkRegisterEp("receiveNodeGhosts(int dir, int width, int height, const Real_t *ghostData)",
      reinterpret_cast<CkCallFnPtr>(_call_receiveNodeGhosts_marshall8), CkMarshallMsg::__idx, __idx, 0+CK_EP_NOKEEP);
  CkRegisterMarshallUnpackFn(epidx, _callmarshall_receiveNodeGhosts_marshall8);
  CkRegisterMessagePupFn(epidx, _marshallmessagepup_receiveNodeGhosts_marshall8);

  return epidx;
}

void CkIndex_Domain::_call_receiveNodeGhosts_marshall8(void* impl_msg, void* impl_obj_void)
{
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  CkMarshallMsg *impl_msg_typed=(CkMarshallMsg *)impl_msg;
  char *impl_buf=impl_msg_typed->msgBuf;
  envelope *env = UsrToEnv(impl_msg_typed);
  PUP::fromMem implP(impl_buf);
  Closure_Domain::receiveNodeGhosts_8_closure* genClosure = new Closure_Domain::receiveNodeGhosts_8_closure();
  implP|genClosure->dir;
  implP|genClosure->width;
  implP|genClosure->height;
  int impl_off_ghostData, impl_cnt_ghostData;
  implP|impl_off_ghostData;
  implP|impl_cnt_ghostData;
  impl_buf+=CK_ALIGN(implP.size(),16);
  genClosure->ghostData = (Real_t *)(impl_buf+impl_off_ghostData);
  genClosure->_impl_marshall = impl_msg_typed;
  CkReferenceMsg(genClosure->_impl_marshall);
  impl_obj->receiveNodeGhosts(genClosure);
  genClosure->deref();
}
int CkIndex_Domain::_callmarshall_receiveNodeGhosts_marshall8(char* impl_buf, void* impl_obj_void) {
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  envelope *env = UsrToEnv(impl_buf);
  PUP::fromMem implP(impl_buf);
  Closure_Domain::receiveNodeGhosts_8_closure* genClosure = new Closure_Domain::receiveNodeGhosts_8_closure();
  implP|genClosure->dir;
  implP|genClosure->width;
  implP|genClosure->height;
  int impl_off_ghostData, impl_cnt_ghostData;
  implP|impl_off_ghostData;
  implP|impl_cnt_ghostData;
  impl_buf+=CK_ALIGN(implP.size(),16);
  genClosure->ghostData = (Real_t *)(impl_buf+impl_off_ghostData);
  impl_obj->receiveNodeGhosts(genClosure);
  genClosure->deref();
  return implP.size();
}
void CkIndex_Domain::_marshallmessagepup_receiveNodeGhosts_marshall8(PUP::er &implDestP,void *impl_msg) {
  CkMarshallMsg *impl_msg_typed=(CkMarshallMsg *)impl_msg;
  char *impl_buf=impl_msg_typed->msgBuf;
  envelope *env = UsrToEnv(impl_msg_typed);
  /*Unmarshall pup'd fields: int dir, int width, int height, const Real_t *ghostData*/
  PUP::fromMem implP(impl_buf);
  PUP::detail::TemporaryObjectHolder<int> dir;
  implP|dir;
  PUP::detail::TemporaryObjectHolder<int> width;
  implP|width;
  PUP::detail::TemporaryObjectHolder<int> height;
  implP|height;
  int impl_off_ghostData, impl_cnt_ghostData;
  implP|impl_off_ghostData;
  implP|impl_cnt_ghostData;
  impl_buf+=CK_ALIGN(implP.size(),16);
  /*Unmarshall arrays:*/
  Real_t *ghostData=(Real_t *)(impl_buf+impl_off_ghostData);
  if (implDestP.hasComments()) implDestP.comment("dir");
  implDestP|dir;
  if (implDestP.hasComments()) implDestP.comment("width");
  implDestP|width;
  if (implDestP.hasComments()) implDestP.comment("height");
  implDestP|height;
  if (implDestP.hasComments()) implDestP.comment("ghostData");
  implDestP.synchronize(PUP::sync_begin_array);
  for (int impl_i=0;impl_i*(sizeof(*ghostData))<impl_cnt_ghostData;impl_i++) {
    implDestP.synchronize(PUP::sync_item);
    implDestP|ghostData[impl_i];
  }
  implDestP.synchronize(PUP::sync_end_array);
}
PUPable_def(SINGLE_ARG(Closure_Domain::receiveNodeGhosts_8_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void receiveElemGhosts(int dir, int width, int height, const Real_t *ghostData);
 */
void CProxy_Domain::receiveElemGhosts(int dir, int width, int height, const Real_t *ghostData, const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  //Marshall: int dir, int width, int height, const Real_t *ghostData
  int impl_off=0;
  int impl_arrstart=0;
  int impl_off_ghostData, impl_cnt_ghostData;
  impl_off_ghostData=impl_off=CK_ALIGN(impl_off,sizeof(Real_t));
  impl_off+=(impl_cnt_ghostData=sizeof(Real_t)*(width*height*3));
  { //Find the size of the PUP'd data
    PUP::sizer implP;
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
    impl_arrstart=CK_ALIGN(implP.size(),16);
    impl_off+=impl_arrstart;
  }
  CkMarshallMsg *impl_msg=CkAllocateMarshallMsg(impl_off,impl_e_opts);
  { //Copy over the PUP'd data
    PUP::toMem implP((void *)impl_msg->msgBuf);
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
  }
  char *impl_buf=impl_msg->msgBuf+impl_arrstart;
  memcpy(impl_buf+impl_off_ghostData,ghostData,impl_cnt_ghostData);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_Domain::idx_receiveElemGhosts_marshall9(),0);
}

// Entry point registration function
int CkIndex_Domain::reg_receiveElemGhosts_marshall9() {
  int epidx = CkRegisterEp("receiveElemGhosts(int dir, int width, int height, const Real_t *ghostData)",
      reinterpret_cast<CkCallFnPtr>(_call_receiveElemGhosts_marshall9), CkMarshallMsg::__idx, __idx, 0+CK_EP_NOKEEP);
  CkRegisterMarshallUnpackFn(epidx, _callmarshall_receiveElemGhosts_marshall9);
  CkRegisterMessagePupFn(epidx, _marshallmessagepup_receiveElemGhosts_marshall9);

  return epidx;
}

void CkIndex_Domain::_call_receiveElemGhosts_marshall9(void* impl_msg, void* impl_obj_void)
{
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  CkMarshallMsg *impl_msg_typed=(CkMarshallMsg *)impl_msg;
  char *impl_buf=impl_msg_typed->msgBuf;
  envelope *env = UsrToEnv(impl_msg_typed);
  PUP::fromMem implP(impl_buf);
  Closure_Domain::receiveElemGhosts_9_closure* genClosure = new Closure_Domain::receiveElemGhosts_9_closure();
  implP|genClosure->dir;
  implP|genClosure->width;
  implP|genClosure->height;
  int impl_off_ghostData, impl_cnt_ghostData;
  implP|impl_off_ghostData;
  implP|impl_cnt_ghostData;
  impl_buf+=CK_ALIGN(implP.size(),16);
  genClosure->ghostData = (Real_t *)(impl_buf+impl_off_ghostData);
  genClosure->_impl_marshall = impl_msg_typed;
  CkReferenceMsg(genClosure->_impl_marshall);
  impl_obj->receiveElemGhosts(genClosure);
  genClosure->deref();
}
int CkIndex_Domain::_callmarshall_receiveElemGhosts_marshall9(char* impl_buf, void* impl_obj_void) {
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  envelope *env = UsrToEnv(impl_buf);
  PUP::fromMem implP(impl_buf);
  Closure_Domain::receiveElemGhosts_9_closure* genClosure = new Closure_Domain::receiveElemGhosts_9_closure();
  implP|genClosure->dir;
  implP|genClosure->width;
  implP|genClosure->height;
  int impl_off_ghostData, impl_cnt_ghostData;
  implP|impl_off_ghostData;
  implP|impl_cnt_ghostData;
  impl_buf+=CK_ALIGN(implP.size(),16);
  genClosure->ghostData = (Real_t *)(impl_buf+impl_off_ghostData);
  impl_obj->receiveElemGhosts(genClosure);
  genClosure->deref();
  return implP.size();
}
void CkIndex_Domain::_marshallmessagepup_receiveElemGhosts_marshall9(PUP::er &implDestP,void *impl_msg) {
  CkMarshallMsg *impl_msg_typed=(CkMarshallMsg *)impl_msg;
  char *impl_buf=impl_msg_typed->msgBuf;
  envelope *env = UsrToEnv(impl_msg_typed);
  /*Unmarshall pup'd fields: int dir, int width, int height, const Real_t *ghostData*/
  PUP::fromMem implP(impl_buf);
  PUP::detail::TemporaryObjectHolder<int> dir;
  implP|dir;
  PUP::detail::TemporaryObjectHolder<int> width;
  implP|width;
  PUP::detail::TemporaryObjectHolder<int> height;
  implP|height;
  int impl_off_ghostData, impl_cnt_ghostData;
  implP|impl_off_ghostData;
  implP|impl_cnt_ghostData;
  impl_buf+=CK_ALIGN(implP.size(),16);
  /*Unmarshall arrays:*/
  Real_t *ghostData=(Real_t *)(impl_buf+impl_off_ghostData);
  if (implDestP.hasComments()) implDestP.comment("dir");
  implDestP|dir;
  if (implDestP.hasComments()) implDestP.comment("width");
  implDestP|width;
  if (implDestP.hasComments()) implDestP.comment("height");
  implDestP|height;
  if (implDestP.hasComments()) implDestP.comment("ghostData");
  implDestP.synchronize(PUP::sync_begin_array);
  for (int impl_i=0;impl_i*(sizeof(*ghostData))<impl_cnt_ghostData;impl_i++) {
    implDestP.synchronize(PUP::sync_item);
    implDestP|ghostData[impl_i];
  }
  implDestP.synchronize(PUP::sync_end_array);
}
PUPable_def(SINGLE_ARG(Closure_Domain::receiveElemGhosts_9_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void receiveNodalMass(int dir, int width, int height, const Real_t *ghostData);
 */
void CProxy_Domain::receiveNodalMass(int dir, int width, int height, const Real_t *ghostData, const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  //Marshall: int dir, int width, int height, const Real_t *ghostData
  int impl_off=0;
  int impl_arrstart=0;
  int impl_off_ghostData, impl_cnt_ghostData;
  impl_off_ghostData=impl_off=CK_ALIGN(impl_off,sizeof(Real_t));
  impl_off+=(impl_cnt_ghostData=sizeof(Real_t)*(width*height));
  { //Find the size of the PUP'd data
    PUP::sizer implP;
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
    impl_arrstart=CK_ALIGN(implP.size(),16);
    impl_off+=impl_arrstart;
  }
  CkMarshallMsg *impl_msg=CkAllocateMarshallMsg(impl_off,impl_e_opts);
  { //Copy over the PUP'd data
    PUP::toMem implP((void *)impl_msg->msgBuf);
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
  }
  char *impl_buf=impl_msg->msgBuf+impl_arrstart;
  memcpy(impl_buf+impl_off_ghostData,ghostData,impl_cnt_ghostData);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_Domain::idx_receiveNodalMass_marshall10(),0);
}

// Entry point registration function
int CkIndex_Domain::reg_receiveNodalMass_marshall10() {
  int epidx = CkRegisterEp("receiveNodalMass(int dir, int width, int height, const Real_t *ghostData)",
      reinterpret_cast<CkCallFnPtr>(_call_receiveNodalMass_marshall10), CkMarshallMsg::__idx, __idx, 0+CK_EP_NOKEEP);
  CkRegisterMarshallUnpackFn(epidx, _callmarshall_receiveNodalMass_marshall10);
  CkRegisterMessagePupFn(epidx, _marshallmessagepup_receiveNodalMass_marshall10);

  return epidx;
}

void CkIndex_Domain::_call_receiveNodalMass_marshall10(void* impl_msg, void* impl_obj_void)
{
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  CkMarshallMsg *impl_msg_typed=(CkMarshallMsg *)impl_msg;
  char *impl_buf=impl_msg_typed->msgBuf;
  envelope *env = UsrToEnv(impl_msg_typed);
  /*Unmarshall pup'd fields: int dir, int width, int height, const Real_t *ghostData*/
  PUP::fromMem implP(impl_buf);
  PUP::detail::TemporaryObjectHolder<int> dir;
  implP|dir;
  PUP::detail::TemporaryObjectHolder<int> width;
  implP|width;
  PUP::detail::TemporaryObjectHolder<int> height;
  implP|height;
  int impl_off_ghostData, impl_cnt_ghostData;
  implP|impl_off_ghostData;
  implP|impl_cnt_ghostData;
  impl_buf+=CK_ALIGN(implP.size(),16);
  /*Unmarshall arrays:*/
  Real_t *ghostData=(Real_t *)(impl_buf+impl_off_ghostData);
  impl_obj->receiveNodalMass(std::move(dir.t), std::move(width.t), std::move(height.t), ghostData);
}
int CkIndex_Domain::_callmarshall_receiveNodalMass_marshall10(char* impl_buf, void* impl_obj_void) {
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  envelope *env = UsrToEnv(impl_buf);
  /*Unmarshall pup'd fields: int dir, int width, int height, const Real_t *ghostData*/
  PUP::fromMem implP(impl_buf);
  PUP::detail::TemporaryObjectHolder<int> dir;
  implP|dir;
  PUP::detail::TemporaryObjectHolder<int> width;
  implP|width;
  PUP::detail::TemporaryObjectHolder<int> height;
  implP|height;
  int impl_off_ghostData, impl_cnt_ghostData;
  implP|impl_off_ghostData;
  implP|impl_cnt_ghostData;
  impl_buf+=CK_ALIGN(implP.size(),16);
  /*Unmarshall arrays:*/
  Real_t *ghostData=(Real_t *)(impl_buf+impl_off_ghostData);
  impl_obj->receiveNodalMass(std::move(dir.t), std::move(width.t), std::move(height.t), ghostData);
  return implP.size();
}
void CkIndex_Domain::_marshallmessagepup_receiveNodalMass_marshall10(PUP::er &implDestP,void *impl_msg) {
  CkMarshallMsg *impl_msg_typed=(CkMarshallMsg *)impl_msg;
  char *impl_buf=impl_msg_typed->msgBuf;
  envelope *env = UsrToEnv(impl_msg_typed);
  /*Unmarshall pup'd fields: int dir, int width, int height, const Real_t *ghostData*/
  PUP::fromMem implP(impl_buf);
  PUP::detail::TemporaryObjectHolder<int> dir;
  implP|dir;
  PUP::detail::TemporaryObjectHolder<int> width;
  implP|width;
  PUP::detail::TemporaryObjectHolder<int> height;
  implP|height;
  int impl_off_ghostData, impl_cnt_ghostData;
  implP|impl_off_ghostData;
  implP|impl_cnt_ghostData;
  impl_buf+=CK_ALIGN(implP.size(),16);
  /*Unmarshall arrays:*/
  Real_t *ghostData=(Real_t *)(impl_buf+impl_off_ghostData);
  if (implDestP.hasComments()) implDestP.comment("dir");
  implDestP|dir;
  if (implDestP.hasComments()) implDestP.comment("width");
  implDestP|width;
  if (implDestP.hasComments()) implDestP.comment("height");
  implDestP|height;
  if (implDestP.hasComments()) implDestP.comment("ghostData");
  implDestP.synchronize(PUP::sync_begin_array);
  for (int impl_i=0;impl_i*(sizeof(*ghostData))<impl_cnt_ghostData;impl_i++) {
    implDestP.synchronize(PUP::sync_item);
    implDestP|ghostData[impl_i];
  }
  implDestP.synchronize(PUP::sync_end_array);
}
PUPable_def(SINGLE_ARG(Closure_Domain::receiveNodalMass_10_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void printEnergy();
 */
void CProxy_Domain::printEnergy(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_Domain::idx_printEnergy_void(),0);
}

// Entry point registration function
int CkIndex_Domain::reg_printEnergy_void() {
  int epidx = CkRegisterEp("printEnergy()",
      reinterpret_cast<CkCallFnPtr>(_call_printEnergy_void), 0, __idx, 0);
  return epidx;
}

void CkIndex_Domain::_call_printEnergy_void(void* impl_msg, void* impl_obj_void)
{
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  impl_obj->printEnergy();
  if(UsrToEnv(impl_msg)->isVarSysMsg() == 0)
    CkFreeSysMsg(impl_msg);
}
PUPable_def(SINGLE_ARG(Closure_Domain::printEnergy_11_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void run();
 */
void CProxy_Domain::run(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckBroadcast(impl_amsg, CkIndex_Domain::idx_run_void(),0);
}

// Entry point registration function
int CkIndex_Domain::reg_run_void() {
  int epidx = CkRegisterEp("run()",
      reinterpret_cast<CkCallFnPtr>(_call_run_void), 0, __idx, 0);
  return epidx;
}

void CkIndex_Domain::_call_run_void(void* impl_msg, void* impl_obj_void)
{
  Domain* impl_obj = static_cast<Domain*>(impl_obj_void);
  impl_obj->_sdag_fnc_run();
  if(UsrToEnv(impl_msg)->isVarSysMsg() == 0)
    CkFreeSysMsg(impl_msg);
}
PUPable_def(SINGLE_ARG(Closure_Domain::run_12_closure))
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: Domain(CkMigrateMessage* impl_msg);
 */

// Entry point registration function
int CkIndex_Domain::reg_Domain_CkMigrateMessage() {
  int epidx = CkRegisterEp("Domain(CkMigrateMessage* impl_msg)",
      reinterpret_cast<CkCallFnPtr>(_call_Domain_CkMigrateMessage), 0, __idx, 0);
  return epidx;
}

void CkIndex_Domain::_call_Domain_CkMigrateMessage(void* impl_msg, void* impl_obj_void)
{
  call_migration_constructor<Domain> c = impl_obj_void;
  c((CkMigrateMessage*)impl_msg);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: Domain();
 */
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void startLB();
 */
void CProxySection_Domain::startLB(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_startLB_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void beginIteration();
 */
void CProxySection_Domain::beginIteration(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_beginIteration_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void resumeNodeIteration();
 */
void CProxySection_Domain::resumeNodeIteration(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_resumeNodeIteration_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void resumeElemIteration();
 */
void CProxySection_Domain::resumeElemIteration(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_resumeElemIteration_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void ResumeFromSync();
 */
void CProxySection_Domain::ResumeFromSync(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_ResumeFromSync_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void updateTimeIncrement(const Real_t &dt);
 */
void CProxySection_Domain::updateTimeIncrement(const Real_t &dt, const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  //Marshall: const Real_t &dt
  int impl_off=0;
  { //Find the size of the PUP'd data
    PUP::sizer implP;
    //Have to cast away const-ness to get pup routine
    implP|(typename std::remove_cv<typename std::remove_reference<Real_t>::type>::type &)dt;
    impl_off+=implP.size();
  }
  CkMarshallMsg *impl_msg=CkAllocateMarshallMsg(impl_off,impl_e_opts);
  { //Copy over the PUP'd data
    PUP::toMem implP((void *)impl_msg->msgBuf);
    //Have to cast away const-ness to get pup routine
    implP|(typename std::remove_cv<typename std::remove_reference<Real_t>::type>::type &)dt;
  }
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_updateTimeIncrement_marshall7(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void receiveNodeGhosts(int dir, int width, int height, const Real_t *ghostData);
 */
void CProxySection_Domain::receiveNodeGhosts(int dir, int width, int height, const Real_t *ghostData, const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  //Marshall: int dir, int width, int height, const Real_t *ghostData
  int impl_off=0;
  int impl_arrstart=0;
  int impl_off_ghostData, impl_cnt_ghostData;
  impl_off_ghostData=impl_off=CK_ALIGN(impl_off,sizeof(Real_t));
  impl_off+=(impl_cnt_ghostData=sizeof(Real_t)*(width*height*3));
  { //Find the size of the PUP'd data
    PUP::sizer implP;
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
    impl_arrstart=CK_ALIGN(implP.size(),16);
    impl_off+=impl_arrstart;
  }
  CkMarshallMsg *impl_msg=CkAllocateMarshallMsg(impl_off,impl_e_opts);
  { //Copy over the PUP'd data
    PUP::toMem implP((void *)impl_msg->msgBuf);
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
  }
  char *impl_buf=impl_msg->msgBuf+impl_arrstart;
  memcpy(impl_buf+impl_off_ghostData,ghostData,impl_cnt_ghostData);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_receiveNodeGhosts_marshall8(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void receiveElemGhosts(int dir, int width, int height, const Real_t *ghostData);
 */
void CProxySection_Domain::receiveElemGhosts(int dir, int width, int height, const Real_t *ghostData, const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  //Marshall: int dir, int width, int height, const Real_t *ghostData
  int impl_off=0;
  int impl_arrstart=0;
  int impl_off_ghostData, impl_cnt_ghostData;
  impl_off_ghostData=impl_off=CK_ALIGN(impl_off,sizeof(Real_t));
  impl_off+=(impl_cnt_ghostData=sizeof(Real_t)*(width*height*3));
  { //Find the size of the PUP'd data
    PUP::sizer implP;
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
    impl_arrstart=CK_ALIGN(implP.size(),16);
    impl_off+=impl_arrstart;
  }
  CkMarshallMsg *impl_msg=CkAllocateMarshallMsg(impl_off,impl_e_opts);
  { //Copy over the PUP'd data
    PUP::toMem implP((void *)impl_msg->msgBuf);
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
  }
  char *impl_buf=impl_msg->msgBuf+impl_arrstart;
  memcpy(impl_buf+impl_off_ghostData,ghostData,impl_cnt_ghostData);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_receiveElemGhosts_marshall9(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void receiveNodalMass(int dir, int width, int height, const Real_t *ghostData);
 */
void CProxySection_Domain::receiveNodalMass(int dir, int width, int height, const Real_t *ghostData, const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  //Marshall: int dir, int width, int height, const Real_t *ghostData
  int impl_off=0;
  int impl_arrstart=0;
  int impl_off_ghostData, impl_cnt_ghostData;
  impl_off_ghostData=impl_off=CK_ALIGN(impl_off,sizeof(Real_t));
  impl_off+=(impl_cnt_ghostData=sizeof(Real_t)*(width*height));
  { //Find the size of the PUP'd data
    PUP::sizer implP;
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
    impl_arrstart=CK_ALIGN(implP.size(),16);
    impl_off+=impl_arrstart;
  }
  CkMarshallMsg *impl_msg=CkAllocateMarshallMsg(impl_off,impl_e_opts);
  { //Copy over the PUP'd data
    PUP::toMem implP((void *)impl_msg->msgBuf);
    implP|dir;
    implP|width;
    implP|height;
    implP|impl_off_ghostData;
    implP|impl_cnt_ghostData;
  }
  char *impl_buf=impl_msg->msgBuf+impl_arrstart;
  memcpy(impl_buf+impl_off_ghostData,ghostData,impl_cnt_ghostData);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_receiveNodalMass_marshall10(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void printEnergy();
 */
void CProxySection_Domain::printEnergy(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_printEnergy_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: void run();
 */
void CProxySection_Domain::run(const CkEntryOptions *impl_e_opts) 
{
  ckCheck();
  void *impl_msg = CkAllocSysMsg(impl_e_opts);
  UsrToEnv(impl_msg)->setMsgtype(ForArrayEltMsg);
  CkArrayMessage *impl_amsg=(CkArrayMessage *)impl_msg;
  impl_amsg->array_setIfNotThere(CkArray_IfNotThere_buffer);
  ckSend(impl_amsg, CkIndex_Domain::idx_run_void(),0);
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
/* DEFS: Domain(CkMigrateMessage* impl_msg);
 */
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void CkIndex_Domain::__register(const char *s, size_t size) {
  __idx = CkRegisterChare(s, size, TypeArray);
  CkRegisterArrayDimensions(__idx, 3);
  CkRegisterBase(__idx, CkIndex_ArrayElement::__idx);
  // REG: Domain();
  idx_Domain_void();
  CkRegisterDefaultCtor(__idx, idx_Domain_void());

  // REG: void startLB();
  idx_startLB_void();

  // REG: void beginIteration();
  idx_beginIteration_void();

  // REG: void resumeNodeIteration();
  idx_resumeNodeIteration_void();

  // REG: void resumeElemIteration();
  idx_resumeElemIteration_void();

  // REG: void ResumeFromSync();
  idx_ResumeFromSync_void();

  // REG: void updateTimeIncrement(const Real_t &dt);
  idx_updateTimeIncrement_marshall7();
  idx_redn_wrapper_updateTimeIncrement_marshall7();

  // REG: void receiveNodeGhosts(int dir, int width, int height, const Real_t *ghostData);
  idx_receiveNodeGhosts_marshall8();

  // REG: void receiveElemGhosts(int dir, int width, int height, const Real_t *ghostData);
  idx_receiveElemGhosts_marshall9();

  // REG: void receiveNodalMass(int dir, int width, int height, const Real_t *ghostData);
  idx_receiveNodalMass_marshall10();

  // REG: void printEnergy();
  idx_printEnergy_void();

  // REG: void run();
  idx_run_void();

  // REG: Domain(CkMigrateMessage* impl_msg);
  idx_Domain_CkMigrateMessage();
  CkRegisterMigCtor(__idx, idx_Domain_CkMigrateMessage());

  Domain::__sdag_register(); // Potentially missing Domain_SDAG_CODE in your class definition?
}
#endif /* CK_TEMPLATES_ONLY */

#ifndef CK_TEMPLATES_ONLY
void Domain::run(){
  CkPrintf("Error> Direct call to SDAG entry method \'%s::%s\'!\n", "Domain", "run()"); 
  CkAbort("Direct SDAG call is not allowed for SDAG entry methods having when constructs. Call such SDAG methods using a proxy"); 
}

#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void Domain::_sdag_fnc_run() {
  _TRACE_END_EXECUTE(); 
  if (!__dep.get()) _sdag_init();
  _slist_0();
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, _sdagEP, CkMyPe(), 0, &projID, this); 
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::run_end() {
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_slist_0() {
  _serial_0();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_slist_0_end() {
  run_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_serial_0() {
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, (_sdag_idx_Domain_serial_0()), CkMyPe(), 0, &projID, this); 
  { // begin serial block
#line 79 "lulesh.ci"

        startIterTime = CmiWallTimer();
      
#line 2223 "lulesh.def.h"
  } // end serial block
  _TRACE_END_EXECUTE(); 
  _for_0();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_for_0() {
  iterations = 0;
  if ( iterations < MAX_ITERATIONS) {
    _slist_1();
  } else {
    _serial_9();
  }
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_for_0_end() {
   iterations++;
  if ( iterations < MAX_ITERATIONS) {
    _slist_1();
  } else {
    _serial_9();
  }
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_slist_1() {
  _if_0();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_slist_1_end() {
  _for_0_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_if_0() {
  if (iterations % 50 == 0) {
    _slist_2();
  } else {
    _if_0_end();
  }
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_if_0_end() {
  _serial_3();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_slist_2() {
  _serial_1();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_slist_2_end() {
  _if_0_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_serial_1() {
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, (_sdag_idx_Domain_serial_1()), CkMyPe(), 0, &projID, this); 
  { // begin serial block
#line 84 "lulesh.ci"
AtSync();
#line 2308 "lulesh.def.h"
  } // end serial block
  _TRACE_END_EXECUTE(); 
  _when_0();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
SDAG::Continuation* Domain::_when_0() {
  SDAG::Buffer* buf0 = __dep->tryFindMessage(0, false, 0, 0);
  if (buf0) {
    __dep->removeMessage(buf0);
    _slist_3();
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
void Domain::_when_0_end() {
  _slist_2_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_slist_3() {
  _serial_2();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_slist_3_end() {
  _when_0_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_serial_2() {
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, (_sdag_idx_Domain_serial_2()), CkMyPe(), 0, &projID, this); 
  { // begin serial block
#line 86 "lulesh.ci"
CkPrintf("Load Balancing\n");
#line 2362 "lulesh.def.h"
  } // end serial block
  _TRACE_END_EXECUTE(); 
  _slist_3_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_serial_3() {
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, (_sdag_idx_Domain_serial_3()), CkMyPe(), 0, &projID, this); 
  { // begin serial block
#line 89 "lulesh.ci"

          beginIteration();
          sendNodeGhosts();
        
#line 2380 "lulesh.def.h"
  } // end serial block
  _TRACE_END_EXECUTE(); 
  _for_1();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_for_1() {
  ghostNodeCount = 0;
  if ( ghostNodeCount < numNodeGhosts) {
    _slist_4();
  } else {
    _serial_5();
  }
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_for_1_end() {
   ghostNodeCount++;
  if ( ghostNodeCount < numNodeGhosts) {
    _slist_4();
  } else {
    _serial_5();
  }
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_slist_4() {
  _when_1();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_slist_4_end() {
  _for_1_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
SDAG::Continuation* Domain::_when_1() {
  SDAG::Buffer* buf0 = __dep->tryFindMessage(1, false, 0, 0);
  if (buf0) {
    __dep->removeMessage(buf0);
    _serial_4(static_cast<Closure_Domain::receiveNodeGhosts_8_closure*>(buf0->cl));
    delete buf0;
    return 0;
  } else {
    SDAG::Continuation* c = new SDAG::Continuation(1);
    c->anyEntries.push_back(1);
    __dep->reg(c);
    return c;
  }
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_when_1_end(Closure_Domain::receiveNodeGhosts_8_closure* gen0) {
  _slist_4_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_serial_4(Closure_Domain::receiveNodeGhosts_8_closure* gen0) {
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, (_sdag_idx_Domain_serial_4()), CkMyPe(), 0, &projID, this); 
  {
    int& dir = gen0->getP0();
    int& width = gen0->getP1();
    int& height = gen0->getP2();
    Real_t*& ghostData = gen0->getP3();
    { // begin serial block
#line 96 "lulesh.ci"

            processNodeGhosts(dir, width, height, ghostData);
          
#line 2465 "lulesh.def.h"
    } // end serial block
  }
  _TRACE_END_EXECUTE(); 
  _when_1_end(gen0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_serial_5() {
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, (_sdag_idx_Domain_serial_5()), CkMyPe(), 0, &projID, this); 
  { // begin serial block
#line 100 "lulesh.ci"

          updateForceGhosts();
          resumeNodeIteration();
          sendElemGhosts();
        
#line 2485 "lulesh.def.h"
  } // end serial block
  _TRACE_END_EXECUTE(); 
  _for_2();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_for_2() {
  ghostElemCount = 0;
  if ( ghostElemCount < numElemGhosts) {
    _slist_5();
  } else {
    _serial_7();
  }
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_for_2_end() {
   ghostElemCount++;
  if ( ghostElemCount < numElemGhosts) {
    _slist_5();
  } else {
    _serial_7();
  }
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_slist_5() {
  _when_2();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_slist_5_end() {
  _for_2_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
SDAG::Continuation* Domain::_when_2() {
  SDAG::Buffer* buf0 = __dep->tryFindMessage(2, false, 0, 0);
  if (buf0) {
    __dep->removeMessage(buf0);
    _serial_6(static_cast<Closure_Domain::receiveElemGhosts_9_closure*>(buf0->cl));
    delete buf0;
    return 0;
  } else {
    SDAG::Continuation* c = new SDAG::Continuation(2);
    c->anyEntries.push_back(2);
    __dep->reg(c);
    return c;
  }
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_when_2_end(Closure_Domain::receiveElemGhosts_9_closure* gen0) {
  _slist_5_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_serial_6(Closure_Domain::receiveElemGhosts_9_closure* gen0) {
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, (_sdag_idx_Domain_serial_6()), CkMyPe(), 0, &projID, this); 
  {
    int& dir = gen0->getP0();
    int& width = gen0->getP1();
    int& height = gen0->getP2();
    Real_t*& ghostData = gen0->getP3();
    { // begin serial block
#line 108 "lulesh.ci"

            processElemGhosts(dir, width, height, ghostData);
          
#line 2570 "lulesh.def.h"
    } // end serial block
  }
  _TRACE_END_EXECUTE(); 
  _when_2_end(gen0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_serial_7() {
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, (_sdag_idx_Domain_serial_7()), CkMyPe(), 0, &projID, this); 
  { // begin serial block
#line 112 "lulesh.ci"

          resumeElemIteration();
        
#line 2588 "lulesh.def.h"
  } // end serial block
  _TRACE_END_EXECUTE(); 
  _when_3();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
SDAG::Continuation* Domain::_when_3() {
  SDAG::Buffer* buf0 = __dep->tryFindMessage(3, false, 0, 0);
  if (buf0) {
    __dep->removeMessage(buf0);
    _serial_8(static_cast<Closure_Domain::updateTimeIncrement_7_closure*>(buf0->cl));
    delete buf0;
    return 0;
  } else {
    SDAG::Continuation* c = new SDAG::Continuation(3);
    c->anyEntries.push_back(3);
    __dep->reg(c);
    return c;
  }
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_when_3_end(Closure_Domain::updateTimeIncrement_7_closure* gen0) {
  _slist_1_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_serial_8(Closure_Domain::updateTimeIncrement_7_closure* gen0) {
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, (_sdag_idx_Domain_serial_8()), CkMyPe(), 0, &projID, this); 
  {
    Real_t& dt = gen0->getP0();
    { // begin serial block
#line 115 "lulesh.ci"


          domain->deltaTime = dt;

          domain->totalTime += domain->deltaTime;
          if (dt == Real_t(0.0)) {
            endIterTime = CmiWallTimer();
            iterTime = endIterTime - startIterTime;
            averageTime();
          }
        
#line 2640 "lulesh.def.h"
    } // end serial block
  }
  _TRACE_END_EXECUTE(); 
  _when_3_end(gen0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_serial_9() {
  CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
  _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, (_sdag_idx_Domain_serial_9()), CkMyPe(), 0, &projID, this); 
  { // begin serial block
#line 128 "lulesh.ci"

        endIterTime = CmiWallTimer();
        iterTime = endIterTime - startIterTime;
        averageTime();
      
#line 2660 "lulesh.def.h"
  } // end serial block
  _TRACE_END_EXECUTE(); 
  _slist_0_end();
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::ResumeFromSync(){
  Closure_Domain::ResumeFromSync_6_closure* genClosure = new Closure_Domain::ResumeFromSync_6_closure();
  ResumeFromSync(genClosure);
  genClosure->deref();
}

#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void Domain::ResumeFromSync(Closure_Domain::ResumeFromSync_6_closure* genClosure){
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
void Domain::receiveNodeGhosts(int dir, int width, int height, Real_t *ghostData){
  Closure_Domain::receiveNodeGhosts_8_closure* genClosure = new Closure_Domain::receiveNodeGhosts_8_closure();
  genClosure->getP0() = dir;
  genClosure->getP1() = width;
  genClosure->getP2() = height;
  genClosure->getP3() = ghostData;
  receiveNodeGhosts(genClosure);
  genClosure->deref();
}

#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void Domain::receiveNodeGhosts(Closure_Domain::receiveNodeGhosts_8_closure* genClosure){
  if (!__dep.get()) _sdag_init();
  __dep->pushBuffer(1, genClosure);
  SDAG::Continuation* c = __dep->tryFindContinuation(1);
  if (c) {
    _TRACE_END_EXECUTE(); 
    _when_1(
    );
    CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
    _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, _sdagEP, CkMyPe(), 0, &projID, this); 
    delete c;
  }
}

#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void Domain::receiveElemGhosts(int dir, int width, int height, Real_t *ghostData){
  Closure_Domain::receiveElemGhosts_9_closure* genClosure = new Closure_Domain::receiveElemGhosts_9_closure();
  genClosure->getP0() = dir;
  genClosure->getP1() = width;
  genClosure->getP2() = height;
  genClosure->getP3() = ghostData;
  receiveElemGhosts(genClosure);
  genClosure->deref();
}

#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void Domain::receiveElemGhosts(Closure_Domain::receiveElemGhosts_9_closure* genClosure){
  if (!__dep.get()) _sdag_init();
  __dep->pushBuffer(2, genClosure);
  SDAG::Continuation* c = __dep->tryFindContinuation(2);
  if (c) {
    _TRACE_END_EXECUTE(); 
    _when_2(
    );
    CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
    _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, _sdagEP, CkMyPe(), 0, &projID, this); 
    delete c;
  }
}

#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void Domain::updateTimeIncrement(Real_t dt){
  Closure_Domain::updateTimeIncrement_7_closure* genClosure = new Closure_Domain::updateTimeIncrement_7_closure();
  genClosure->getP0() = dt;
  updateTimeIncrement(genClosure);
  genClosure->deref();
}

#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void Domain::updateTimeIncrement(Closure_Domain::updateTimeIncrement_7_closure* genClosure){
  if (!__dep.get()) _sdag_init();
  __dep->pushBuffer(3, genClosure);
  SDAG::Continuation* c = __dep->tryFindContinuation(3);
  if (c) {
    _TRACE_END_EXECUTE(); 
    _when_3(
    );
    CmiObjId projID = this->ckGetArrayIndex().getProjectionID();
    _TRACE_BEGIN_EXECUTE_DETAILED(-1, -1, _sdagEP, CkMyPe(), 0, &projID, this); 
    delete c;
  }
}

#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void Domain::_sdag_init() { // Potentially missing Domain_SDAG_CODE in your class definition?
  __dep.reset(new SDAG::Dependency(4,4));
  __dep->addDepends(0,0);
  __dep->addDepends(1,1);
  __dep->addDepends(2,2);
  __dep->addDepends(3,3);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::__sdag_init() { // Potentially missing Domain_SDAG_CODE in your class definition?
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
void Domain::_sdag_pup(PUP::er &p) {  // Potentially missing Domain_SDAG_CODE in your class definition?
  p|__dep;
}
#endif /* CK_TEMPLATES_ONLY */
#ifndef CK_TEMPLATES_ONLY
void Domain::__sdag_register() { // Potentially missing Domain_SDAG_CODE in your class definition?
  (void)_sdag_idx_Domain_serial_0();
  (void)_sdag_idx_Domain_serial_1();
  (void)_sdag_idx_Domain_serial_2();
  (void)_sdag_idx_Domain_serial_3();
  (void)_sdag_idx_Domain_serial_4();
  (void)_sdag_idx_Domain_serial_5();
  (void)_sdag_idx_Domain_serial_6();
  (void)_sdag_idx_Domain_serial_7();
  (void)_sdag_idx_Domain_serial_8();
  (void)_sdag_idx_Domain_serial_9();
  PUPable_reg(SINGLE_ARG(Closure_Domain::startLB_2_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::beginIteration_3_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::resumeNodeIteration_4_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::resumeElemIteration_5_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::ResumeFromSync_6_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::updateTimeIncrement_7_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::receiveNodeGhosts_8_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::receiveElemGhosts_9_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::receiveNodalMass_10_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::printEnergy_11_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::run_12_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::startLB_2_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::beginIteration_3_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::resumeNodeIteration_4_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::resumeElemIteration_5_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::ResumeFromSync_6_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::updateTimeIncrement_7_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::receiveNodeGhosts_8_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::receiveElemGhosts_9_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::receiveNodalMass_10_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::printEnergy_11_closure));
  PUPable_reg(SINGLE_ARG(Closure_Domain::run_12_closure));
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_idx_Domain_serial_0() { // Potentially missing Domain_SDAG_CODE in your class definition?
  static int epidx = _sdag_reg_Domain_serial_0();
  return epidx;
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_reg_Domain_serial_0() { // Potentially missing Domain_SDAG_CODE in your class definition?
  return CkRegisterEp("Domain_serial_0", NULL, 0, CkIndex_Domain::__idx, 0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_idx_Domain_serial_1() { // Potentially missing Domain_SDAG_CODE in your class definition?
  static int epidx = _sdag_reg_Domain_serial_1();
  return epidx;
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_reg_Domain_serial_1() { // Potentially missing Domain_SDAG_CODE in your class definition?
  return CkRegisterEp("Domain_serial_1", NULL, 0, CkIndex_Domain::__idx, 0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_idx_Domain_serial_2() { // Potentially missing Domain_SDAG_CODE in your class definition?
  static int epidx = _sdag_reg_Domain_serial_2();
  return epidx;
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_reg_Domain_serial_2() { // Potentially missing Domain_SDAG_CODE in your class definition?
  return CkRegisterEp("Domain_serial_2", NULL, 0, CkIndex_Domain::__idx, 0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_idx_Domain_serial_3() { // Potentially missing Domain_SDAG_CODE in your class definition?
  static int epidx = _sdag_reg_Domain_serial_3();
  return epidx;
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_reg_Domain_serial_3() { // Potentially missing Domain_SDAG_CODE in your class definition?
  return CkRegisterEp("Domain_serial_3", NULL, 0, CkIndex_Domain::__idx, 0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_idx_Domain_serial_4() { // Potentially missing Domain_SDAG_CODE in your class definition?
  static int epidx = _sdag_reg_Domain_serial_4();
  return epidx;
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_reg_Domain_serial_4() { // Potentially missing Domain_SDAG_CODE in your class definition?
  return CkRegisterEp("Domain_serial_4", NULL, 0, CkIndex_Domain::__idx, 0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_idx_Domain_serial_5() { // Potentially missing Domain_SDAG_CODE in your class definition?
  static int epidx = _sdag_reg_Domain_serial_5();
  return epidx;
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_reg_Domain_serial_5() { // Potentially missing Domain_SDAG_CODE in your class definition?
  return CkRegisterEp("Domain_serial_5", NULL, 0, CkIndex_Domain::__idx, 0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_idx_Domain_serial_6() { // Potentially missing Domain_SDAG_CODE in your class definition?
  static int epidx = _sdag_reg_Domain_serial_6();
  return epidx;
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_reg_Domain_serial_6() { // Potentially missing Domain_SDAG_CODE in your class definition?
  return CkRegisterEp("Domain_serial_6", NULL, 0, CkIndex_Domain::__idx, 0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_idx_Domain_serial_7() { // Potentially missing Domain_SDAG_CODE in your class definition?
  static int epidx = _sdag_reg_Domain_serial_7();
  return epidx;
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_reg_Domain_serial_7() { // Potentially missing Domain_SDAG_CODE in your class definition?
  return CkRegisterEp("Domain_serial_7", NULL, 0, CkIndex_Domain::__idx, 0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_idx_Domain_serial_8() { // Potentially missing Domain_SDAG_CODE in your class definition?
  static int epidx = _sdag_reg_Domain_serial_8();
  return epidx;
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_reg_Domain_serial_8() { // Potentially missing Domain_SDAG_CODE in your class definition?
  return CkRegisterEp("Domain_serial_8", NULL, 0, CkIndex_Domain::__idx, 0);
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_idx_Domain_serial_9() { // Potentially missing Domain_SDAG_CODE in your class definition?
  static int epidx = _sdag_reg_Domain_serial_9();
  return epidx;
}
#endif /* CK_TEMPLATES_ONLY */


#ifndef CK_TEMPLATES_ONLY
int Domain::_sdag_reg_Domain_serial_9() { // Potentially missing Domain_SDAG_CODE in your class definition?
  return CkRegisterEp("Domain_serial_9", NULL, 0, CkIndex_Domain::__idx, 0);
}
#endif /* CK_TEMPLATES_ONLY */



#ifndef CK_TEMPLATES_ONLY
void _registerlulesh(void)
{
  static int _done = 0; if(_done) return; _done = 1;
  CkRegisterReadonly("mainProxy","CProxy_Main",sizeof(mainProxy),(void *) &mainProxy,__xlater_roPup_mainProxy);

  CkRegisterReadonly("elemDimX","int",sizeof(elemDimX),(void *) &elemDimX,__xlater_roPup_elemDimX);

  CkRegisterReadonly("elemDimY","int",sizeof(elemDimY),(void *) &elemDimY,__xlater_roPup_elemDimY);

  CkRegisterReadonly("elemDimZ","int",sizeof(elemDimZ),(void *) &elemDimZ,__xlater_roPup_elemDimZ);

  CkRegisterReadonly("blockDimX","int",sizeof(blockDimX),(void *) &blockDimX,__xlater_roPup_blockDimX);

  CkRegisterReadonly("blockDimY","int",sizeof(blockDimY),(void *) &blockDimY,__xlater_roPup_blockDimY);

  CkRegisterReadonly("blockDimZ","int",sizeof(blockDimZ),(void *) &blockDimZ,__xlater_roPup_blockDimZ);

  CkRegisterReadonly("ghostDimX","int",sizeof(ghostDimX),(void *) &ghostDimX,__xlater_roPup_ghostDimX);

  CkRegisterReadonly("ghostDimY","int",sizeof(ghostDimY),(void *) &ghostDimY,__xlater_roPup_ghostDimY);

  CkRegisterReadonly("ghostDimZ","int",sizeof(ghostDimZ),(void *) &ghostDimZ,__xlater_roPup_ghostDimZ);

  CkRegisterReadonly("chareDimX","int",sizeof(chareDimX),(void *) &chareDimX,__xlater_roPup_chareDimX);

  CkRegisterReadonly("chareDimY","int",sizeof(chareDimY),(void *) &chareDimY,__xlater_roPup_chareDimY);

  CkRegisterReadonly("chareDimZ","int",sizeof(chareDimZ),(void *) &chareDimZ,__xlater_roPup_chareDimZ);

  CkRegisterReadonly("charesPerPE","double",sizeof(charesPerPE),(void *) &charesPerPE,__xlater_roPup_charesPerPE);

  CkRegisterReadonly("numElems","int",sizeof(numElems),(void *) &numElems,__xlater_roPup_numElems);

  CkRegisterReadonly("numNodes","int",sizeof(numNodes),(void *) &numNodes,__xlater_roPup_numNodes);

  CkRegisterReadonly("ghostElems","int",sizeof(ghostElems),(void *) &ghostElems,__xlater_roPup_ghostElems);

  CkRegisterReadonly("frontOffset","int",sizeof(frontOffset),(void *) &frontOffset,__xlater_roPup_frontOffset);

  CkRegisterReadonly("backOffset","int",sizeof(backOffset),(void *) &backOffset,__xlater_roPup_backOffset);

  CkRegisterReadonly("rightOffset","int",sizeof(rightOffset),(void *) &rightOffset,__xlater_roPup_rightOffset);

  CkRegisterReadonly("leftOffset","int",sizeof(leftOffset),(void *) &leftOffset,__xlater_roPup_leftOffset);

  CkRegisterReadonly("upOffset","int",sizeof(upOffset),(void *) &upOffset,__xlater_roPup_upOffset);

  CkRegisterReadonly("downOffset","int",sizeof(downOffset),(void *) &downOffset,__xlater_roPup_downOffset);

  CkRegisterReadonly("stopTime","Real_t",sizeof(stopTime),(void *) &stopTime,__xlater_roPup_stopTime);

  CkRegisterReadonly("lbFrequency","int",sizeof(lbFrequency),(void *) &lbFrequency,__xlater_roPup_lbFrequency);

  CkRegisterReadonly("cpFrequency","int",sizeof(cpFrequency),(void *) &cpFrequency,__xlater_roPup_cpFrequency);

  _registerInitCall(registerMinReal,1);

  _registerInitCall(registerAveTime,1);

/* REG: mainchare Main: Chare{
Main(CkArgMsg* impl_msg);
void averageTimeCheckin(CkReductionMsg* impl_msg);
void initCheckin(CkReductionMsg* impl_msg);
Main(CkMigrateMessage* impl_msg);
};
*/
  CkIndex_Main::__register("Main", sizeof(Main));

/* REG: array Domain: ArrayElement{
Domain();
void startLB();
void beginIteration();
void resumeNodeIteration();
void resumeElemIteration();
void ResumeFromSync();
void updateTimeIncrement(const Real_t &dt);
void receiveNodeGhosts(int dir, int width, int height, const Real_t *ghostData);
void receiveElemGhosts(int dir, int width, int height, const Real_t *ghostData);
void receiveNodalMass(int dir, int width, int height, const Real_t *ghostData);
void printEnergy();
void run();
Domain(CkMigrateMessage* impl_msg);
};
*/
  CkIndex_Domain::__register("Domain", sizeof(Domain));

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
void CBase_Domain::virtual_pup(PUP::er &p) {
    recursive_pup<Domain>(dynamic_cast<Domain*>(this), p);
}
#endif /* CK_TEMPLATES_ONLY */
