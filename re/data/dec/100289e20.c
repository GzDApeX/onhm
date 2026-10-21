// ==== CallbackPVPListOverTime @ 100289e20 ====

/* DlgPVPTopList::CallbackPVPListOverTime(void*, int) */

void __thiscall
DlgPVPTopList::CallbackPVPListOverTime(DlgPVPTopList *this,void *param_1,int param_2)

{
  undefined8 uVar1;
  long lVar2;
  
  if (param_2 == 0) {
    Reset(this);
    if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
       (lVar2 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0), lVar2 != 0)) {
      uVar1 = CStringManager::GetString(0x209e);
      DlgMsgBox::ShowMsg(lVar2,uVar1,0,10,2,1,0,1,1,"","",0,0x10,DAT_100feb0e0,DAT_100feb0e0,0);
    }
  }
  return;
}
