// ==== SetItem @ 100331a78 ====

/* CGemEmbed::SetItem(int) */

bool __thiscall CGemEmbed::SetItem(CGemEmbed *this,int param_1)

{
  CGemEmbed *this_00;
  long lVar1;
  
  this_00 = (CGemEmbed *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar1 = _GetItemInBag(this_00,param_1);
  if (lVar1 == 0) {
    _Reset(this);
  }
  else {
    *(int *)(this + 0x1c0) = param_1;
    *(undefined4 *)(this + 0x1e8) = 1;
    *(undefined1 *)(*(long *)(this + 0x18) + 0x103) = 1;
    *(undefined1 *)(*(long *)(this + 0x78) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x90) + 0x103) = 0;
    _ResetItemSlotShow(this);
    SfxUI::Play2DSfx(0x26,*(undefined8 *)(this + 0x188),0);
  }
  return lVar1 != 0;
}
