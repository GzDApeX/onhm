// ==== MsgBoxCallback @ 100317a9c ====

/* DlgTrade::MsgBoxCallback(void*) */

void __thiscall DlgTrade::MsgBoxCallback(DlgTrade *this,void *param_1)

{
  long lVar1;
  ulonglong uVar2;
  
  if ((*(long *)(this + 8) == 0) || ((*(byte *)(*(long *)(this + 8) + 0x103) & 1) == 0)) {
    if (*(int *)param_1 != 2) {
      CGameSession::SendPlayerTradeRefuse
                (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(this + 0x3e0));
      return;
    }
    lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    if (lVar1 != 0) {
      uVar2 = *(ulonglong *)(lVar1 + 0x8920);
      if ((uVar2 != *(ulonglong *)(this + 0x3e0)) || (*(ulonglong *)(lVar1 + 0x8998) != uVar2)) {
        *(undefined8 *)(lVar1 + 0x8920) = 0;
        *(undefined4 *)(lVar1 + 0x8928) = 0;
        *(undefined1 *)(lVar1 + 0x8990) = 0;
        *(undefined8 *)(lVar1 + 0x892c) = 0xffffffffffffffff;
        *(undefined8 *)(lVar1 + 0x8934) = 0xffffffffffffffff;
        *(undefined8 *)(lVar1 + 0x893c) = 0xffffffffffffffff;
        *(undefined8 *)(lVar1 + 0x8950) = 0;
        *(undefined8 *)(lVar1 + 0x8948) = 0;
        *(undefined8 *)(lVar1 + 0x8960) = 0;
        *(undefined8 *)(lVar1 + 0x8958) = 0;
        *(undefined8 *)(lVar1 + 0x8970) = 0;
        *(undefined8 *)(lVar1 + 0x8968) = 0;
        *(undefined8 *)(lVar1 + 0x8980) = 0;
        *(undefined8 *)(lVar1 + 0x8978) = 0;
        *(undefined8 *)(lVar1 + 0x8988) = 0;
        PlayerTradeTargetData::Reset((PlayerTradeTargetData *)(lVar1 + 0x8998));
        uVar2 = *(ulonglong *)(this + 0x3e0);
        *(ulonglong *)(lVar1 + 0x8920) = uVar2;
        *(ulonglong *)(lVar1 + 0x8998) = uVar2;
      }
      CGameSession::SendPlayerTradeAccept(*(CGameSession **)PTR_s_instance_100f7da70,uVar2);
      (**(code **)(*(long *)this + 0x88))(this,1,1);
      *(undefined4 *)param_1 = 0x6b;
    }
  }
  return;
}
