// ==== GiveupItems @ 100266ab4 ====

/* DlgLootDice::GiveupItems() */

void __thiscall DlgLootDice::GiveupItems(DlgLootDice *this)

{
  long *plVar1;
  undefined *puVar2;
  long lVar3;
  long *plVar4;
  
  puVar2 = PTR_s_instance_100f7da70;
  lVar3 = *(long *)(this + 0x2e8);
  while (lVar3 != 0) {
    CGameSession::SendRollRequest
              (*(CGameSession **)puVar2,*(ulonglong *)(*(long *)(this + 0x2d8) + 0x118),
               *(int *)(*(long *)(this + 0x2d8) + 0x30),false);
    plVar4 = *(long **)(this + 0x2d8);
    lVar3 = *plVar4;
    plVar1 = (long *)plVar4[1];
    *(long **)(lVar3 + 8) = plVar1;
    *plVar1 = lVar3;
    *(long *)(this + 0x2e8) = *(long *)(this + 0x2e8) + -1;
    Item::~Item((Item *)(plVar4 + 2));
    operator_delete(plVar4);
    lVar3 = *(long *)(this + 0x2e8);
  }
  return;
}
