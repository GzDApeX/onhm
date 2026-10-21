// ==== onReleased @ 100228978 ====

/* DlgGuildList::onReleased(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgGuildList::onReleased(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  ButtonUnitGroup::onReleased
            ((ButtonUnitGroup *)(param_1 + 0x230),(character *)(ulong)(uint)param_3);
  ScrollCycle::onReleased(*(char **)(param_1 + 0x228),param_2,param_3,param_4);
  return;
}
