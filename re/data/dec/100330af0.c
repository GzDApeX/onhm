// ==== _CheckItemAndGem @ 100330af0 ====

/* CGemEmbed::_CheckItemAndGem(int) */

undefined8 __thiscall CGemEmbed::_CheckItemAndGem(CGemEmbed *this,int param_1)

{
  uint uVar1;
  int iVar2;
  long lVar3;
  undefined8 uVar4;
  long lVar5;
  Item *this_00;
  
  lVar3 = _GetItemInBag(this,*(int *)(this + 0x1c0));
  if (lVar3 == 0) {
    uVar4 = 0xffffffff;
  }
  else if (*(uint *)(this + 0x1e4) < 3) {
    uVar1 = *(uint *)(lVar3 + (ulong)*(uint *)(this + 0x1e4) * 4 + 0xac);
    if (param_1 == 4) {
      if (uVar1 < 2) {
        return 0xfffffffc;
      }
    }
    else if (param_1 == 3) {
      if (uVar1 != 0) {
        return 0xfffffffb;
      }
      lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      if ((0x1d0 < *(uint *)(this + 0x1e0)) ||
         (this_00 = *(Item **)(*(long *)(lVar5 + 0x8900) + (ulong)*(uint *)(this + 0x1e0) * 8 + 0x70
                              ), this_00 == (Item *)0x0)) {
        return 0xfffffffa;
      }
      iVar2 = *(int *)(lVar3 + (ulong)*(uint *)(this + 0x1e4) * 4 + 0xb8);
      lVar3 = Item::GetProto(this_00);
      if (iVar2 != *(int *)(lVar3 + 0x20c)) {
        return 0xfffffff9;
      }
    }
    else if ((param_1 == 2) && (uVar1 != 1)) {
      return 0xfffffffd;
    }
    uVar4 = 0;
  }
  else {
    uVar4 = 0xfffffffe;
  }
  return uVar4;
}
