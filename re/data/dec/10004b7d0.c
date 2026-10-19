// ==== SpellRequested @ 10004b7d0 ====

/* LootPrizeRouting::SpellRequested(unsigned int, unsigned long long) */

void LootPrizeRouting::SpellRequested(uint param_1,ulonglong param_2)

{
  undefined *puVar1;
  int iVar2;
  StaticObject *this;
  CTableCache *pCVar3;
  CTableCache *pCVar4;
  long lVar5;
  Spell_Effect aSStack_230 [24];
  int local_218;
  int iStack_214;
  void *local_1d8;
  char local_1c1;
  void *local_1c0;
  char local_1a9;
  void *local_1a8;
  char local_191;
  SpellPrototype aSStack_190 [16];
  void *local_180;
  char local_169;
  void *local_150;
  char local_139;
  undefined4 local_124;
  int local_e0 [40];
  
  this = (StaticObject *)ObjectMgr::GetStaticObject(*(ObjectMgr **)PTR_s_instance_100f7dbe0,param_2)
  ;
  if (((this != (StaticObject *)0x0) &&
      (iVar2 = StaticObject::CanInteractive(this), puVar1 = PTR_s_instance_100f7da60, iVar2 != 0))
     && (*(uint *)(this + 0x650) == 0 || *(uint *)(this + 0x650) == param_1)) {
    pCVar3 = DatabaseMgr::GetTable<SpellPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    pCVar4 = DatabaseMgr::GetTable<Spell_Effect>(*(DatabaseMgr **)puVar1);
    SpellPrototype::SpellPrototype(aSStack_190);
    if ((pCVar3 != (CTableCache *)0x0 && pCVar4 != (CTableCache *)0x0) &&
       (iVar2 = (**(code **)(*(long *)pCVar3 + 0x18))(pCVar3,param_1,aSStack_190), iVar2 != 0)) {
      lVar5 = 0;
      do {
        Spell_Effect::Spell_Effect(aSStack_230);
        if ((*(int *)((long)local_e0 + lVar5) != 0) &&
           (iVar2 = (**(code **)(*(long *)pCVar4 + 0x18))
                              (pCVar4,*(int *)((long)local_e0 + lVar5),aSStack_230),
           (iVar2 != 0 && local_218 == 0) && iStack_214 == 5)) {
          FUN_10004cf74(&DAT_100fdb488,param_2,param_1,local_124);
          FUN_10004d070(aSStack_230);
          break;
        }
        if (local_191 < '\0') {
          operator_delete(local_1a8);
        }
        if (local_1a9 < '\0') {
          operator_delete(local_1c0);
        }
        if (local_1c1 < '\0') {
          operator_delete(local_1d8);
        }
        lVar5 = lVar5 + 4;
      } while (lVar5 != 0x18);
    }
    if (local_139 < '\0') {
      operator_delete(local_150);
    }
    if (local_169 < '\0') {
      operator_delete(local_180);
    }
  }
  return;
}
