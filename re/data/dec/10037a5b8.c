// ==== UpdateButtonCheck @ 10037a5b8 ====

/* CPageAuctionList::UpdateButtonCheck() */

void __thiscall CPageAuctionList::UpdateButtonCheck(CPageAuctionList *this)

{
  int iVar1;
  undefined *puVar2;
  RenderFX *this_00;
  character *pcVar3;
  
  puVar2 = PTR_s_instance_100f7db78;
  RenderFX::GotoFrame(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),
                      *(character **)(this + 0x268),0,false);
  RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x278),0,false);
  RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x288),0,false);
  RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x298),0,false);
  iVar1 = *(int *)(this + 0x65c);
  if (iVar1 < 5) {
    if (iVar1 == 1) {
      this_00 = *(RenderFX **)(*(long *)puVar2 + 0x28);
      pcVar3 = *(character **)(this + 0x278);
    }
    else {
      if (iVar1 != 4) {
        return;
      }
      this_00 = *(RenderFX **)(*(long *)puVar2 + 0x28);
      pcVar3 = *(character **)(this + 0x268);
    }
  }
  else if (iVar1 == 5) {
    this_00 = *(RenderFX **)(*(long *)puVar2 + 0x28);
    pcVar3 = *(character **)(this + 0x288);
  }
  else {
    if (iVar1 != 6) {
      return;
    }
    this_00 = *(RenderFX **)(*(long *)puVar2 + 0x28);
    pcVar3 = *(character **)(this + 0x298);
  }
  RenderFX::GotoFrame(this_00,pcVar3,1,false);
  return;
}
