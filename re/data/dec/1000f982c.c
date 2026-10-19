// ==== CastTargetStaticObject @ 1000f982c ====

/* SpellCastTarget::CastTargetStaticObject(Unit*) */

undefined4 SpellCastTarget::CastTargetStaticObject(Unit *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar2 = 0x8000;
  if (*(ulong *)param_1 >> 0x20 != 0x12) {
    uVar2 = 0x8002;
  }
  uVar1 = 0x800e;
  if (*(ulong *)param_1 != 0) {
    uVar1 = uVar2;
  }
  return uVar1;
}
