// ==== onReleased @ 100271828 ====

/* DlgMailRead::onReleased(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
DlgMailRead::onReleased
          (DlgMailRead *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  ButtonUnitGroup::onReleased((ButtonUnitGroup *)(this + 0x340),param_2);
                    /* WARNING: Could not recover jumptable at 0x000100271888. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(long **)(this + 0x18) + 0x28))
            (*(long **)(this + 0x18),param_1,param_2,param_3,param_4);
  return;
}
