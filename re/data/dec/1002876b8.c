// ==== DlgPVPSetting @ 1002876b8 ====

/* DlgPVPSetting::DlgPVPSetting(BaseMenu*, char const*, DlgBase*) */

void __thiscall
DlgPVPSetting::DlgPVPSetting(DlgPVPSetting *this,BaseMenu *param_1,char *param_2,DlgBase *param_3)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)DlgBase::DlgBase((DlgBase *)this,param_1,param_2,param_3);
  *puVar1 = &PTR_ShowEffectFinish_100e87e70;
  *(undefined1 *)(puVar1[1] + 0x103) = 0;
  return;
}
