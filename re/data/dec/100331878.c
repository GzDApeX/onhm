// ==== _GetNeedUnlockToolNum @ 100331878 ====

/* CGemEmbed::_GetNeedUnlockToolNum(int&) */

undefined4 __thiscall CGemEmbed::_GetNeedUnlockToolNum(CGemEmbed *this,int *param_1)

{
  undefined4 uVar1;
  long lVar2;
  uint uVar3;
  
  lVar2 = _GetItemInBag(this,*(int *)(this + 0x1c0));
  if (lVar2 == 0) {
    uVar1 = 1;
    *param_1 = 1;
  }
  else {
    uVar3 = (uint)(*(int *)(lVar2 + 0xb0) != 1);
    if (*(int *)(lVar2 + 0xac) != 1) {
      uVar3 = uVar3 + 1;
    }
    if (*(int *)(lVar2 + 0xb4) != 1) {
      uVar3 = uVar3 + 1;
    }
    *param_1 = (uint)(uVar3 != 0);
    uVar1 = *(undefined4 *)(&DAT_100d144a8 + (ulong)uVar3 * 4);
  }
  return uVar1;
}
