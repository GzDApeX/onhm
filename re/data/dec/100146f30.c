// ==== UpdateGround @ 100146f30 ====

/* StaticObject::UpdateGround() */

void __thiscall StaticObject::UpdateGround(StaticObject *this)

{
  if (*(int *)(this + 0x64c) == 4) {
    return;
  }
  Unit::UpdateGround((Unit *)this);
  return;
}
