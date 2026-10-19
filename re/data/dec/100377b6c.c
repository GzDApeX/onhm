// ==== _StartInput @ 100377b6c ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CPageAuction::_StartInput(int) */

void __thiscall CPageAuction::_StartInput(CPageAuction *this,int param_1)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  DlgMsgInput *pDVar3;
  
  pDVar3 = *(DlgMsgInput **)(*(long *)PTR_s_instance_100f7db78 + 0x430);
  if (pDVar3 != (DlgMsgInput *)0x0) {
    puVar1 = operator_new(0x28);
    uVar2 = 0;
    *puVar1 = &PTR_FUN_100e908c8;
    puVar1[1] = MessageInputCallback;
    puVar1[2] = 0;
    puVar1[3] = this;
    *(int *)(puVar1 + 4) = param_1;
    if ((uint)param_1 < 5) {
      uVar2 = CStringManager::GetString(*(int *)(&DAT_100d14e7c + (ulong)(uint)param_1 * 4));
    }
    DlgMsgInput::StartInput(pDVar3,uVar2,ram0x000100ff0688,puVar1,100,1);
    return;
  }
  return;
}
