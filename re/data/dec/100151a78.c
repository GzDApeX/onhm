// ==== RideOnMount @ 100151a78 ====

/* Unit::RideOnMount(bool) */

undefined8 Unit::RideOnMount(bool param_1)

{
  int iVar1;
  Unit *this;
  
  this = (Unit *)(ulong)param_1;
  iVar1 = (**(code **)(*(long *)this + 0x128))();
  if ((iVar1 == 0) ||
     (((*(long *)(this + 0xa8) != 0 && ((*(byte *)(*(long *)(this + 0xa8) + 0x44) >> 2 & 1) != 0))
      && (*(long *)(this + 0x80) != 0)))) {
    iVar1 = LocatableObject::RideOnMount(param_1);
    if (*(long *)(this + 0x88) != 0) {
      if (**(int **)(this + 0x18) == 0x20a) {
        System::Println("%u-------SetMountPrimAnm(%s)----------");
      }
      std::string::assign((char *)(this + 0x210));
      if (*(long *)(this + 0x88) != 0) {
        if (**(int **)(this + 0x18) == 0x20a) {
          System::Println("%u-------SetMountSecAnm(%s)----------");
        }
        std::string::assign((char *)(this + 0x240));
      }
    }
    if (((byte)this[0x5f1] & 1) == 0) {
      std::string::assign((char *)(this + 0x278));
      *(undefined4 *)(this + 0x2d8) = 0x3f800000;
    }
    (**(code **)(*(long *)this + 0x168))(this,"ride_wait");
    (**(code **)(*(long *)this + 0x150))(this,0x21);
    if (iVar1 != 0) {
      ReloadUnitMount(this);
      return 1;
    }
  }
  return 0;
}
