// ==== LoadPlayerTitles @ 100135ed8 ====

/* Player::LoadPlayerTitles(INetPacket&) */

Player * __thiscall Player::LoadPlayerTitles(Player *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  uint uVar3;
  CTableCache *pCVar4;
  Player *pPVar5;
  undefined4 *puVar6;
  int iVar7;
  int local_80 [3];
  undefined4 local_74;
  undefined4 **local_70;
  undefined4 *puStack_68;
  Player *local_60;
  undefined4 *local_58;
  
  *(undefined8 *)(this + 0x6a0) = *(undefined8 *)(this + 0x698);
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  pPVar5 = this;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    iVar7 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    puVar2 = PTR_s_instance_100f7da60;
    if (0 < iVar7) {
      do {
        uVar1 = *(long *)(param_1 + 0x18) + 4;
        if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
          local_74 = *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
          *(ulong *)(param_1 + 0x18) = uVar1;
        }
        Title::Title((Title *)local_80);
        pCVar4 = DatabaseMgr::GetTable<Title>(*(DatabaseMgr **)puVar2);
        pPVar5 = (Player *)(**(code **)(*(long *)pCVar4 + 0x18))(pCVar4,local_74,local_80);
        if (local_80[0] != 0) {
          local_58 = *(undefined4 **)(this + 0x6a0);
          local_70 = &local_58;
          puStack_68 = &local_74;
          local_60 = this + 0x698;
          if (local_58 < *(undefined4 **)(this + 0x6a8)) {
            puVar6 = local_58 + 1;
            *local_58 = local_74;
          }
          else {
            FUN_10001aedc(&local_70);
            puVar6 = local_58;
          }
          *(undefined4 **)(this + 0x6a0) = puVar6;
          uVar3 = _printf("========load titles id %d\n");
          pPVar5 = (Player *)(ulong)uVar3;
        }
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
  }
  return pPVar5;
}
