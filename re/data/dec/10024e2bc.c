// ==== DlgLeaderBoard @ 10024e2bc ====

/* DlgLeaderBoard::DlgLeaderBoard(BaseMenu*, char const*, DlgBase*) */

void __thiscall
DlgLeaderBoard::DlgLeaderBoard
          (DlgLeaderBoard *this,BaseMenu *param_1,char *param_2,DlgBase *param_3)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)DlgBase::DlgBase((DlgBase *)this,param_1,param_2,param_3);
  *puVar1 = &PTR_ShowEffectFinish_100e84b00;
  *(undefined1 *)((long)puVar1 + 0x256) = 0;
  *(undefined2 *)(puVar1 + 0x4b) = 0;
  *(undefined4 *)(puVar1 + 0x6f) = 0;
  *(undefined1 *)((long)puVar1 + 0x37c) = 0;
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
  puVar1[0x5b] = 0;
  puVar1[0x5a] = 0;
  puVar1[0x5c] = 0;
  *(undefined1 *)(puVar1[1] + 0x103) = 0;
  return;
}
