// ==== RenameRequestOver @ 10023cf64 ====

/* DlgInputNameIG::RenameRequestOver(int) */

void __thiscall DlgInputNameIG::RenameRequestOver(DlgInputNameIG *this,int param_1)

{
  int iVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  long lVar4;
  
  UIWaitMgr::CancelWait(*(UIWaitMgr **)PTR_s_instance_100f7dbe8,0x186a5);
  if (param_1 == 0) {
    SfxUI::Play2DSfx(0x2c,0,0);
    lVar4 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
    puVar2 = operator_new(0x20);
    *puVar2 = &PTR_FUN_100e83690;
    puVar2[1] = CallbackRenameSuccess;
    puVar2[2] = 0;
    puVar2[3] = this;
    if (lVar4 == 0) {
      return;
    }
    iVar1 = 0x6d4;
  }
  else {
    SfxUI::Play2DSfx(0x2d,0,0);
    lVar4 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
    puVar2 = operator_new(0x20);
    *puVar2 = &PTR_FUN_100e83690;
    puVar2[1] = CallbackRequestError;
    puVar2[2] = 0;
    puVar2[3] = this;
    if (lVar4 == 0) {
      return;
    }
    iVar1 = 0x6d3;
  }
  uVar3 = CStringManager::GetString(iVar1);
  DlgMsgBox::ShowMsg(lVar4,uVar3,puVar2,10,2,1,0,0,1,"","",0,0x10,DAT_100fe8420,DAT_100fe8420,0);
  return;
}
