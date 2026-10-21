// ==== ~DlgLeaderBoard @ 10024e3f4 ====

/* DlgLeaderBoard::~DlgLeaderBoard() */

void __thiscall DlgLeaderBoard::~DlgLeaderBoard(DlgLeaderBoard *this)

{
  void *pvVar1;
  long *plVar2;
  
  *(undefined ***)this = &PTR_ShowEffectFinish_100e84b00;
  if (*(long *)(this + 0x228) != 0) {
    pvVar1 = (void *)FUN_100188ea4();
    operator_delete(pvVar1);
    *(undefined8 *)(this + 0x228) = 0;
  }
  this[0x256] = (DlgLeaderBoard)0x0;
  plVar2 = *(long **)PTR_s_instance_100f7da78;
  *(undefined8 *)PTR_s_instance_100f7da78 = 0;
  if (plVar2 != (long *)0x0) {
    (**(code **)(*plVar2 + 8))();
  }
  pvVar1 = *(void **)(this + 0x260);
  if (pvVar1 != (void *)0x0) {
    *(void **)(this + 0x268) = pvVar1;
    operator_delete(pvVar1);
  }
  pvVar1 = (void *)DlgBase::~DlgBase((DlgBase *)this);
  operator_delete(pvVar1);
  return;
}
