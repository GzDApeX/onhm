// ==== DlgPVPTopList @ 10028905c ====

/* DlgPVPTopList::DlgPVPTopList(BaseMenu*, char const*, DlgBase*) */

DlgPVPTopList * __thiscall
DlgPVPTopList::DlgPVPTopList(DlgPVPTopList *this,BaseMenu *param_1,char *param_2,DlgBase *param_3)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)DlgBase::DlgBase((DlgBase *)this,param_1,param_2,param_3);
  *puVar1 = &PTR_ShowEffectFinish_100e88008;
  *(undefined1 *)((long)puVar1 + 0x256) = 0;
  *(undefined4 *)(puVar1 + 0x4b) = 0;
  puVar1[0x5c] = 0;
  puVar1[0x5e] = 0;
  puVar1[0x5d] = 0;
  puVar1[0x60] = 0;
  puVar1[0x62] = 0;
  puVar1[0x61] = 0;
  puVar1[0x67] = 0;
  puVar1[0x69] = 0;
  puVar1[0x68] = 0;
  puVar1[0x4d] = 0;
  puVar1[0x4c] = 0;
  puVar1[0x4f] = 0;
  puVar1[0x4e] = 0;
  puVar1[0x51] = 0;
  puVar1[0x50] = 0;
  puVar1[0x53] = 0;
  puVar1[0x52] = 0;
  puVar1[0x55] = 0;
  puVar1[0x54] = 0;
  puVar1[0x57] = 0;
  puVar1[0x56] = 0;
  puVar1[0x59] = 0;
  puVar1[0x58] = 0;
  *(undefined1 *)(puVar1[1] + 0x103) = 0;
  std::string::assign((char *)(puVar1 + 0x5c));
  *(undefined8 *)(this + 0x2f8) = 0;
  std::string::assign((char *)(this + 0x300));
  *(undefined2 *)(this + 0x318) = 0xff00;
  *(undefined4 *)(this + 0x31c) = 0;
  *(undefined2 *)(this + 800) = 0;
  *(undefined4 *)(this + 0x334) = 0;
  *(undefined8 *)(this + 0x32c) = 0;
  *(undefined8 *)(this + 0x324) = 0;
  std::string::assign((char *)(puVar1 + 0x67));
  *(undefined2 *)(this + 0x350) = 0xff00;
  *(undefined4 *)(this + 0x354) = 0;
  *(undefined2 *)(this + 0x358) = 0;
  *(undefined4 *)(this + 0x364) = 0;
  *(undefined8 *)(this + 0x35c) = 0;
  return this;
}
