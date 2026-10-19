// ==== onSpellSuccess @ 1001e551c ====

/* DlgBusinessSkills::onSpellSuccess(unsigned int) */

void __thiscall DlgBusinessSkills::onSpellSuccess(DlgBusinessSkills *this,uint param_1)

{
  int iVar1;
  
  if ((*(long *)(this + 0x2c8) != 0) && (*(uint *)(*(long *)(this + 0x2c8) + 0x278) == param_1)) {
    if (*(uint *)(*(long *)(this + 0x2c0) + 0x1ec) != 0) {
      CSoundUtility::StopSoundByKey(*(uint *)(*(long *)(this + 0x2c0) + 0x1ec),0);
      *(undefined4 *)(*(long *)(this + 0x2c0) + 0x1ec) = 0;
    }
    SfxUI::Play2DSfx(0x3b,0,0);
    iVar1 = (**(code **)(**(long **)(this + 0x2c8) + 0xa0))();
    if (iVar1 != 0) {
      *(undefined4 *)(*(long *)(this + 0x2c8) + 0x280) =
           *(undefined4 *)(*(long *)(this + 0x2c8) + 0x27c);
    }
    ProductsGroup::_updateProductsTableText(*(ProductsGroup **)(this + 0x2c0));
    ProductsGroup::_updateNeedScroText(*(ProductsGroup **)(this + 0x2c0));
    ProductsGroup::_updateMakeDetailText(*(ProductsGroup **)(this + 0x2c0));
    RefreshLevelText(this);
    return;
  }
  return;
}
