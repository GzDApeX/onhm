// ==== HandleCharacterCreate @ 10001fcb8 ====

/* CGameSession::HandleCharacterCreate(INetPacket&) */

void __thiscall CGameSession::HandleCharacterCreate(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  bool bVar3;
  DlgInputName *this_00;
  
  this[0x118c8] = (CGameSession)0x0;
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    this_00 = *(DlgInputName **)(*(long *)PTR_s_instance_100f7db80 + 0x2c8);
  }
  else {
    iVar2 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    this_00 = *(DlgInputName **)(*(long *)PTR_s_instance_100f7db80 + 0x2c8);
    if (iVar2 != 0x5001) {
      __canPlay = 1;
      bVar3 = false;
      goto LAB_10001fd54;
    }
  }
  RefreshCharacterList(this);
  if (this_00 == (DlgInputName *)0x0) {
    return;
  }
  bVar3 = true;
LAB_10001fd54:
  DlgInputName::CreateRespon(this_00,bVar3);
  return;
}
