// ==== RefreshLootState @ 100146600 ====

/* StaticObject::RefreshLootState(bool) */

void __thiscall StaticObject::RefreshLootState(StaticObject *this,bool param_1)

{
  char *pcVar1;
  undefined4 uVar2;
  char *pcVar3;
  
  if (param_1) {
    if (*(int *)(this + 0x644) == 1) {
      return;
    }
    pcVar3 = "opened";
    uVar2 = 1;
    pcVar1 = "opening";
  }
  else {
    if (*(int *)(this + 0x644) == 0) {
      return;
    }
    uVar2 = 0;
    pcVar3 = "closed";
    pcVar1 = "closing";
  }
  *(undefined4 *)(this + 0x644) = uVar2;
  Unit::SetPrimAnm((Unit *)this,pcVar1);
  (**(code **)(*(long *)this + 0x168))(this,pcVar3);
                    /* WARNING: Could not recover jumptable at 0x000100146684. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)this + 0x150))(this,10);
  return;
}
