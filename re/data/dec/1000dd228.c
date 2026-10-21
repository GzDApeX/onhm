// ==== RefreshCurCost @ 1000dd228 ====

/* ChangeOutward::RefreshCurCost() */

void __thiscall ChangeOutward::RefreshCurCost(ChangeOutward *this)

{
  long lVar1;
  
  if (*(int *)this == *(int *)(this + 0x1c)) {
    if (*(int *)(this + 4) == *(int *)(this + 0x20)) {
      if ((((*(int *)(this + 8) == *(int *)(this + 0x24)) &&
           (*(int *)(this + 0xc) == *(int *)(this + 0x28))) &&
          (*(int *)(this + 0x10) == *(int *)(this + 0x2c))) &&
         ((*(int *)(this + 0x14) == *(int *)(this + 0x30) &&
          (*(int *)(this + 0x18) == *(int *)(this + 0x34))))) {
        *(undefined4 *)(this + 0x44) = 0;
        return;
      }
      lVar1 = 0x40;
    }
    else {
      lVar1 = 0x3c;
    }
  }
  else {
    lVar1 = 0x38;
  }
  *(undefined4 *)(this + 0x44) = *(undefined4 *)(this + lVar1);
  return;
}
