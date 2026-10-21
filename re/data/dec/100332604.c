// ==== _GetNeedRemoveGemToolNum @ 100332604 ====

/* CGemEmbed::_GetNeedRemoveGemToolNum() */

undefined4 __thiscall CGemEmbed::_GetNeedRemoveGemToolNum(CGemEmbed *this)

{
  long lVar1;
  
  if ((*(uint *)(this + 0x1e4) < 3) &&
     (*(Item **)(this + (ulong)*(uint *)(this + 0x1e4) * 8 + 0x1c8) != (Item *)0x0)) {
    lVar1 = Item::GetProto(*(Item **)(this + (ulong)*(uint *)(this + 0x1e4) * 8 + 0x1c8));
    if (0xfffffff8 < *(int *)(lVar1 + 0x208) - 8U) {
      return *(undefined4 *)(&DAT_100d144b4 + (ulong)(*(int *)(lVar1 + 0x208) - 1) * 4);
    }
  }
  return 1;
}
