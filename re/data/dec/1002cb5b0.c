// ==== onClicked @ 1002cb5b0 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgSplitItem::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgSplitItem::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int iVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  ulong uVar4;
  long lVar5;
  CPageAuction *this;
  DlgMsgInput *pDVar6;
  DlgSell *this_00;
  DlgStorageBox *this_01;
  DlgItem *this_02;
  
  uVar4 = (ulong)(uint)param_3;
  if (uVar4 != *(ulong *)(param_1 + 0x268)) {
    if (uVar4 != *(ulong *)(param_1 + 0x288)) {
      if (uVar4 != *(ulong *)(param_1 + 0x280)) {
        return;
      }
      lVar5 = *(long *)PTR_s_instance_100f7db78;
      this_02 = *(DlgItem **)(lVar5 + 0x2e8);
      this_01 = *(DlgStorageBox **)(lVar5 + 0x518);
      this_00 = *(DlgSell **)(lVar5 + 0x388);
      this = *(CPageAuction **)(*(long *)(lVar5 + 0x448) + 0x260);
      iVar1 = (**(code **)(*(long *)this_02 + 0xa0))(this_02);
      if (iVar1 == 0) {
        iVar1 = (**(code **)(*(long *)this_01 + 0xa0))(this_01);
        if (iVar1 == 0) {
          iVar1 = (**(code **)(*(long *)this_00 + 0xa0))(this_00);
          if (iVar1 == 0) {
            iVar1 = (**(code **)(*(long *)this + 0xa0))(this);
            if (iVar1 != 0) {
              CPageAuction::DoSplit(this,*(int *)(param_1 + 0x29c));
            }
          }
          else {
            DlgSell::DoSplit(this_00,*(int *)(param_1 + 0x29c));
          }
        }
        else {
          DlgStorageBox::DoSplit(this_01,*(int *)(param_1 + 0x29c));
        }
      }
      else {
        DlgItem::DoSplit(this_02,*(int *)(param_1 + 0x29c));
      }
    }
                    /* WARNING: Could not recover jumptable at 0x0001002cb748. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
    return;
  }
  pDVar6 = *(DlgMsgInput **)(*(long *)PTR_s_instance_100f7db78 + 0x430);
  if (pDVar6 == (DlgMsgInput *)0x0) {
    return;
  }
  puVar2 = operator_new(0x20);
  *puVar2 = &PTR_FUN_100e8af70;
  puVar2[1] = SetTextField;
  puVar2[2] = 0;
  puVar2[3] = param_1;
  uVar3 = CStringManager::GetString(0x54f);
  DlgMsgInput::StartInput(pDVar6,uVar3,ram0x000100fecb38,puVar2,3,1);
  return;
}
