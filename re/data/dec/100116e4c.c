// ==== HasQuestObjective @ 100116e4c ====

/* Hero::HasQuestObjective(OBJECT_TYPE, unsigned int) */

bool __thiscall Hero::HasQuestObjective(Hero *this,int param_2,uint param_3)

{
  Hero *pHVar1;
  Hero *pHVar2;
  
  if (param_2 == 0x12) {
    this = this + 0x8058;
    for (pHVar1 = *(Hero **)this; pHVar2 = this, pHVar1 != (Hero *)0x0; pHVar1 = *(Hero **)pHVar1) {
      while (*(uint *)(pHVar1 + 0x1c) <= param_3) {
        pHVar2 = pHVar1;
        if ((param_3 == *(uint *)(pHVar1 + 0x1c)) ||
           (pHVar1 = *(Hero **)(pHVar1 + 8), pHVar2 = this, pHVar1 == (Hero *)0x0))
        goto LAB_100116ec0;
      }
    }
  }
  else {
    if (param_2 != 0x40a) {
      return false;
    }
    this = this + 0x8040;
    for (pHVar1 = *(Hero **)this; pHVar2 = this, pHVar1 != (Hero *)0x0; pHVar1 = *(Hero **)pHVar1) {
      while (*(uint *)(pHVar1 + 0x1c) <= param_3) {
        pHVar2 = pHVar1;
        if ((param_3 == *(uint *)(pHVar1 + 0x1c)) ||
           (pHVar1 = *(Hero **)(pHVar1 + 8), pHVar2 = this, pHVar1 == (Hero *)0x0))
        goto LAB_100116ec0;
      }
    }
  }
LAB_100116ec0:
  return pHVar2 != this;
}
