// ==== _StartInput @ 10037f658 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CPageBid::_StartInput(int) */

void __thiscall CPageBid::_StartInput(CPageBid *this,int param_1)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  int iVar3;
  DlgMsgInput *pDVar4;
  
  pDVar4 = *(DlgMsgInput **)(*(long *)PTR_s_instance_100f7db78 + 0x430);
  if (pDVar4 != (DlgMsgInput *)0x0) {
    puVar1 = operator_new(0x28);
    *puVar1 = &PTR_FUN_100e916b8;
    puVar1[1] = MessageInputCallback;
    puVar1[2] = 0;
    puVar1[3] = this;
    *(int *)(puVar1 + 4) = param_1;
    iVar3 = 0x36c;
    if (param_1 != 0) {
      iVar3 = 0x36d;
    }
    uVar2 = CStringManager::GetString(iVar3);
    DlgMsgInput::StartInput(pDVar4,uVar2,ram0x000100ff08c8,puVar1,100,param_1 != 0);
    return;
  }
  return;
}
