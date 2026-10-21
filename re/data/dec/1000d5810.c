// ==== ProcessEvent @ 1000d5810 ====

/* CastMountSpell::ProcessEvent(Hero*) */

Hero __thiscall CastMountSpell::ProcessEvent(CastMountSpell *this,Hero *param_1)

{
  uint uVar1;
  Hero HVar2;
  
  HVar2 = param_1[0x94];
  if (((HVar2 == (Hero)0x1) && (*(long *)(param_1 + 0xa8) != 0)) &&
     (uVar1 = *(uint *)(*(long *)(param_1 + 0xa8) + 0x38), uVar1 != 0)) {
    Hero::CastSpell(param_1,uVar1,0);
  }
  return HVar2;
}
