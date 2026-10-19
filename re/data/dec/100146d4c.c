// ==== IsHeroQuestRelation @ 100146d4c ====

/* StaticObject::IsHeroQuestRelation() */

void __thiscall StaticObject::IsHeroQuestRelation(StaticObject *this)

{
  Hero *pHVar1;
  
  pHVar1 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (pHVar1 != (Hero *)0x0) {
    Hero::HasQuestObjective(pHVar1,0x12,*(undefined4 *)(this + 0x654));
    return;
  }
  return;
}
