// ==== CallbackOnOverOutward @ 1000de0fc ====

/* ChangeOutward::CallbackOnOverOutward(void*, int) */

ChangeOutward * __thiscall
ChangeOutward::CallbackOnOverOutward(ChangeOutward *this,void *param_1,int param_2)

{
  undefined8 uVar1;
  long lVar2;
  
  if (((param_2 != 0) && (*(long *)PTR_s_instance_100f7db80 != 0)) &&
     (lVar2 = *(long *)(*(long *)PTR_s_instance_100f7db80 + 0x2a8), lVar2 != 0)) {
    uVar1 = CStringManager::GetString(0x209e);
    this = (ChangeOutward *)
           DlgMsgBox::ShowMsg(lVar2,uVar1,0,10,2,1,0,1,1,"","",0,0x10,DAT_100fdf2b0,DAT_100fdf2b0,0)
    ;
  }
  return this;
}
