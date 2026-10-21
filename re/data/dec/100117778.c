// ==== LoadPlayerTitles @ 100117778 ====

/* Hero::LoadPlayerTitles(INetPacket&) */

Hero * __thiscall Hero::LoadPlayerTitles(Hero *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  uint uVar3;
  CTableCache *pCVar4;
  Hero *pHVar5;
  undefined4 *puVar6;
  int iVar7;
  int aiStack_80 [3];
  undefined4 uStack_74;
  undefined4 **ppuStack_70;
  undefined4 *puStack_68;
  Hero *pHStack_60;
  undefined4 *puStack_58;
  
  *(undefined8 *)(this + 0x6a0) = *(undefined8 *)(this + 0x698);
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  pHVar5 = this;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    iVar7 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    puVar2 = PTR_s_instance_100f7da60;
    if (0 < iVar7) {
      do {
        uVar1 = *(long *)(param_1 + 0x18) + 4;
        if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
          uStack_74 = *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
          *(ulong *)(param_1 + 0x18) = uVar1;
        }
        Title::Title((Title *)aiStack_80);
        pCVar4 = DatabaseMgr::GetTable<Title>(*(DatabaseMgr **)puVar2);
        pHVar5 = (Hero *)(**(code **)(*(long *)pCVar4 + 0x18))(pCVar4,uStack_74,aiStack_80);
        if (aiStack_80[0] != 0) {
          puStack_58 = *(undefined4 **)(this + 0x6a0);
          ppuStack_70 = &puStack_58;
          puStack_68 = &uStack_74;
          pHStack_60 = this + 0x698;
          if (puStack_58 < *(undefined4 **)(this + 0x6a8)) {
            puVar6 = puStack_58 + 1;
            *puStack_58 = uStack_74;
          }
          else {
            FUN_10001aedc(&ppuStack_70);
            puVar6 = puStack_58;
          }
          *(undefined4 **)(this + 0x6a0) = puVar6;
          uVar3 = _printf("========load titles id %d\n");
          pHVar5 = (Hero *)(ulong)uVar3;
        }
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
  }
  return pHVar5;
}
