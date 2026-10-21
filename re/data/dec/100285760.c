// ==== DlgPVPBattleResult @ 100285760 ====

/* DlgPVPBattleResult::DlgPVPBattleResult(BaseMenu*, char const*, DlgBase*) */

DlgPVPBattleResult * __thiscall
DlgPVPBattleResult::DlgPVPBattleResult
          (DlgPVPBattleResult *this,BaseMenu *param_1,char *param_2,DlgBase *param_3)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)DlgBase::DlgBase((DlgBase *)this,param_1,param_2,param_3);
  *puVar1 = &PTR_ShowEffectFinish_100e87b40;
  _bzero(puVar1 + 0x4b,0x280);
  *(undefined1 *)(*(long *)(this + 8) + 0x103) = 0;
  return this;
}
