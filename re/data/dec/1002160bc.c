// ==== onClicked @ 1002160bc ====

/* DlgFirstTopupGiftBag::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&)
    */

void DlgFirstTopupGiftBag::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  DlgBase::onClicked(param_1,param_2,param_3,param_4);
  if ((ulong)(uint)param_3 == *(ulong *)(param_1 + 0x268)) {
    (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
    DlgStore::OpenRuneStoneStore();
    return;
  }
  if ((ulong)(uint)param_3 != *(ulong *)(param_1 + 0x260)) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x000100216138. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
  return;
}
