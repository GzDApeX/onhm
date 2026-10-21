// ==== Init @ 100285804 ====

/* DlgPVPBattleResult::Init() */

void __thiscall DlgPVPBattleResult::Init(DlgPVPBattleResult *this)

{
  undefined *puVar1;
  bool bVar2;
  undefined8 uVar3;
  bool bVar4;
  long lVar5;
  DlgPVPBattleResult *pDVar6;
  long lVar7;
  char acStack_e8 [128];
  long local_68;
  
  puVar1 = PTR_s_instance_100f7db78;
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"btnClose",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x4d8) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtTitleBattleResult",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x4e0) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtArenaPoint",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x4e8) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtTipAutoClose",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x4f0) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtDamage",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x4f8) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtHeal",*(character **)(this + 8))
  ;
  *(undefined8 *)(this + 0x500) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtKill",*(character **)(this + 8))
  ;
  *(undefined8 *)(this + 0x508) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtDeadTime",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x510) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtRankChange",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x518) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtRank",*(character **)(this + 8))
  ;
  lVar7 = 0;
  *(undefined8 *)(this + 0x520) = uVar3;
  bVar2 = true;
  do {
    bVar4 = bVar2;
    _sprintf(acStack_e8,"sub%02d");
    pDVar6 = this + lVar7 * 0x140 + 600;
    lVar5 = *(long *)puVar1;
    lVar7 = 0;
    if (lVar5 != 0) {
      lVar7 = lVar5 + 8;
    }
    uVar3 = RenderFX::Find(*(RenderFX **)(lVar5 + 0x28),acStack_e8,*(character **)(this + 8));
    FUN_100285b18(pDVar6,lVar7,uVar3);
    *(undefined1 *)(*(long *)(pDVar6 + 8) + 0x103) = 0;
    _sprintf(acStack_e8,"sub%02d");
    lVar5 = *(long *)puVar1;
    lVar7 = 0;
    if (lVar5 != 0) {
      lVar7 = lVar5 + 8;
    }
    uVar3 = RenderFX::Find(*(RenderFX **)(lVar5 + 0x28),acStack_e8,*(character **)(this + 8));
    FUN_100285b18(pDVar6 + 0x50,lVar7,uVar3);
    *(undefined1 *)(*(long *)(pDVar6 + 0x58) + 0x103) = 0;
    _sprintf(acStack_e8,"sub%02d");
    lVar5 = *(long *)puVar1;
    lVar7 = 0;
    if (lVar5 != 0) {
      lVar7 = lVar5 + 8;
    }
    uVar3 = RenderFX::Find(*(RenderFX **)(lVar5 + 0x28),acStack_e8,*(character **)(this + 8));
    FUN_100285b18(pDVar6 + 0xa0,lVar7,uVar3);
    *(undefined1 *)(*(long *)(pDVar6 + 0xa8) + 0x103) = 0;
    _sprintf(acStack_e8,"sub%02d");
    lVar5 = *(long *)puVar1;
    lVar7 = 0;
    if (lVar5 != 0) {
      lVar7 = lVar5 + 8;
    }
    uVar3 = RenderFX::Find(*(RenderFX **)(lVar5 + 0x28),acStack_e8,*(character **)(this + 8));
    FUN_100285b18(pDVar6 + 0xf0,lVar7,uVar3);
    *(undefined1 *)(*(long *)(pDVar6 + 0xf8) + 0x103) = 0;
    lVar7 = 1;
    bVar2 = false;
  } while (bVar4);
  (**(code **)(*(long *)this + 0xd0))(this);
  *(undefined1 *)(*(long *)(this + 8) + 0x103) = 0;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
