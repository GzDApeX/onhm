// ==== HandleReceiveGiftBag @ 100045170 ====

/* CGameSession::HandleReceiveGiftBag(INetPacket&) */

INetPacket * CGameSession::HandleReceiveGiftBag(INetPacket *param_1)

{
  undefined8 uVar1;
  STOREM *this;
  long lVar2;
  
  if (*(long *)(*(long *)PTR_s_instance_100f7db80 + 0x278) != 0) {
    *(undefined1 *)(*(long *)(*(long *)(*(long *)PTR_s_instance_100f7db80 + 0x278) + 800) + 0x103) =
         0;
  }
  this = *(STOREM **)PTR_s_instance_100f7dba0;
  if (this == (STOREM *)0x0) {
    this = operator_new(0x6f8);
    STOREM::STOREM(this);
    param_1 = (INetPacket *)(**(code **)(*(long *)this + 0x10))(this,0);
  }
  lVar2 = *(long *)(this + 0x268);
  if (lVar2 != 0) {
    uVar1 = CStringManager::GetString(0x8ca);
    param_1 = (INetPacket *)
              DlgMsgBox::ShowMsg(lVar2,uVar1,0,10,2,3,0,0,1,"","",0,0x10,DAT_100fdb150,DAT_100fdb150
                                 ,0);
  }
  return param_1;
}
