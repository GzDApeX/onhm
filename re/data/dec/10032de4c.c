// ==== onClicked @ 10032de4c ====

/* CGemCombined::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void CGemCombined::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  long lVar1;
  
  if ((ulong)(uint)param_3 != *(ulong *)(param_1 + 0x58)) {
    if (((ulong)(uint)param_3 == *(ulong *)(param_1 + 200)) && (*(int *)(param_1 + 0x1d4) == 1)) {
      lVar1 = _GetItemInBag((CGemCombined *)param_1,*(int *)(param_1 + 0x1b8));
      if (lVar1 == 0) goto LAB_10032dec4;
      if (*(int *)(param_1 + 0x1d4) == 1) {
        _ShowCombinedMsg((CGemCombined *)param_1);
        return;
      }
    }
    return;
  }
  SfxUI::Play2DSfx(9,*(ulong *)(param_1 + 0x58),0);
LAB_10032dec4:
  _Reset((CGemCombined *)param_1);
  return;
}
