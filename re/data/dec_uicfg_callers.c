// refs to 0x1000697a0:
//   from Entry Point  (no fn)
//   from 10118c5f8  (no fn)
//   from 100069cb8  in HandleSpellInit @ 100069c20

// ==== HandleSpellInit @ 100069c20 ====

/* CGameSession::HandleSpellInit(INetPacket&) */

void __thiscall CGameSession::HandleSpellInit(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ushort uVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  ulong uVar6;
  long lVar7;
  ulong uVar8;
  uint uVar9;
  uint uVar10;
  ulong uVar11;
  ulong uVar12;
  ulong uVar13;
  undefined4 local_48;
  undefined1 local_44;
  undefined2 local_42;
  
  uVar11 = *(long *)(param_1 + 0x18) + 2;
  if (uVar11 <= *(ulong *)(param_1 + 0x28)) {
    uVar2 = *(ushort *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    uVar10 = (uint)uVar2;
    *(ulong *)(param_1 + 0x18) = uVar11;
    if (uVar2 != 0) {
      uVar9 = 0;
      do {
        uVar11 = *(long *)(param_1 + 0x18) + 4;
        if (uVar11 <= *(ulong *)(param_1 + 0x28)) {
          uVar9 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
          *(ulong *)(param_1 + 0x18) = uVar11;
        }
        Hero::AddSpell(*(Hero **)(this + 0x5c0),uVar9);
        uVar10 = uVar10 - 1;
      } while (uVar10 != 0);
    }
  }
  _LoadTalent(this,param_1);
  iVar5 = _LoadUiConfig(this,param_1);
  if (iVar5 != 0) {
    iVar5 = 0;
    uVar11 = 0;
    uVar12 = 0;
    uVar13 = 0;
    do {
      uVar6 = *(ulong *)(param_1 + 0x18);
      uVar1 = uVar6 + 4;
      uVar8 = *(ulong *)(param_1 + 0x28);
      if (uVar1 <= uVar8) {
        uVar11 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar6);
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar6 = uVar1;
      }
      uVar1 = uVar6 + 1;
      if (uVar1 <= uVar8) {
        uVar12 = (ulong)*(byte *)(*(long *)(param_1 + 0x10) + uVar6);
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar6 = uVar1;
      }
      if (uVar6 + 2 <= uVar8) {
        uVar13 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar6);
        *(ulong *)(param_1 + 0x18) = uVar6 + 2;
      }
      Hero::AddSpellToSlot(*(Hero **)(this + 0x5c0),iVar5,uVar13 << 0x30 | uVar12 << 0x20 | uVar11);
      iVar5 = iVar5 + 1;
    } while (iVar5 != 6);
    uVar10 = 0;
    local_48 = 0;
    local_44 = 0;
    local_42 = 0;
    do {
      uVar12 = *(ulong *)(param_1 + 0x18);
      uVar11 = uVar12 + 4;
      uVar13 = *(ulong *)(param_1 + 0x28);
      if (uVar11 <= uVar13) {
        local_48 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar12);
        *(ulong *)(param_1 + 0x18) = uVar11;
        uVar12 = uVar11;
      }
      uVar11 = uVar12 + 1;
      if (uVar11 <= uVar13) {
        local_44 = *(undefined1 *)(*(long *)(param_1 + 0x10) + uVar12);
        *(ulong *)(param_1 + 0x18) = uVar11;
        uVar12 = uVar11;
      }
      if (uVar12 + 2 <= uVar13) {
        local_42 = *(undefined2 *)(*(long *)(param_1 + 0x10) + uVar12);
        *(ulong *)(param_1 + 0x18) = uVar12 + 2;
      }
      Hero::AddShortcutToSlot(*(Hero **)(this + 0x5c0),uVar10,(ActionBarSlot *)&local_48);
      uVar10 = uVar10 + 1;
    } while (uVar10 != 0x24);
    Hero::LoadSpellProto(*(Hero **)(this + 0x5c0),0);
    puVar3 = PTR_s_instance_100f7db78;
    lVar7 = *(long *)PTR_s_instance_100f7db78;
    if ((lVar7 != 0) && (*(char *)(lVar7 + 0x7fc) == '\x01')) {
      ButtonSwitch::RefreshSpell(*(ButtonSwitch **)(lVar7 + 600));
      DlgBusinessSkills::RefreshBusinessSkill(*(DlgBusinessSkills **)(*(long *)puVar3 + 0x4a8));
      puVar4 = PTR_s_instance_100f7dbe0;
      lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      if ((lVar7 != 0) &&
         (lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4), lVar7 == *(long *)(this + 0x5c0))) {
        DlgTalent::UpdateItem(*(DlgTalent **)(*(long *)puVar3 + 0x3b0));
        DlgSpellTalent::UpdateItem(*(DlgSpellTalent **)(*(long *)puVar3 + 0x3a8));
        DlgShortcutBar::UpdateItem(*(DlgShortcutBar **)(*(long *)puVar3 + 0x2a0));
      }
    }
  }
  return;
}



