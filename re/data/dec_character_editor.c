// ==== HandleUpdateMoney @ 10002b184 ====

/* CGameSession::HandleUpdateMoney(INetPacket&) */

void __thiscall CGameSession::HandleUpdateMoney(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  Object *this_00;
  uint uVar2;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  this_00 = (Object *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  Object::SetU32Value(this_00,0x3b,uVar2);
  return;
}



// ==== HandlePlayerGetMoney @ 100026054 ====

/* CGameSession::HandlePlayerGetMoney(INetPacket&) */

void __thiscall CGameSession::HandlePlayerGetMoney(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  ItemMsgPacket *pIVar3;
  ulong uVar4;
  ulong uVar5;
  
  pIVar3 = operator_new(0x28);
  *(undefined8 *)(pIVar3 + 8) = 0;
  *(undefined8 *)pIVar3 = 0;
  *(undefined8 *)(pIVar3 + 0x18) = 0;
  *(undefined8 *)(pIVar3 + 0x10) = 0;
  *(undefined8 *)(pIVar3 + 0x20) = 0;
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar5 + 4;
  uVar4 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar4) {
    *(undefined4 *)pIVar3 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar5 + 8;
    uVar5 = uVar1;
    uVar1 = uVar2;
  }
  if (uVar1 <= uVar4) {
    *(undefined4 *)(pIVar3 + 4) = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  Draw2dMsgMgr::AddMsgPack(*(Draw2dMsgMgr **)PTR_s_instance_100f7da90,pIVar3,false);
  return;
}



// ==== GetMoney @ 100117268 ====

/* Hero::GetMoney(CurrencyType) */

undefined4 __thiscall Hero::GetMoney(Hero *this,int param_2)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (param_2 < 4) {
    if (param_2 < 2) {
      if (param_2 == 0) {
        return *(undefined4 *)(*(long *)(this + 0x18) + 0xec);
      }
      if (param_2 == 1) {
        return *(undefined4 *)(*(long *)(this + 0x18) + 0xf4);
      }
    }
    else {
      if (param_2 == 2) {
        return *(undefined4 *)(*(long *)(this + 0x18) + 0xf8);
      }
      if (param_2 == 3) {
        return *(undefined4 *)(*(long *)(this + 0x18) + 0xfc);
      }
    }
  }
  else if (param_2 < 8) {
    if (param_2 == 4) {
      return *(undefined4 *)(*(long *)(this + 0x18) + 0x130);
    }
    if (param_2 == 6) {
      return *(undefined4 *)(*(long *)(this + 0x18) + 0x100);
    }
  }
  else if (param_2 == 8) {
    uVar1 = *(undefined4 *)(*(long *)(this + 0x18) + 0x140);
  }
  else if (param_2 == 100) {
    return *(undefined4 *)(this + 0x6e0);
  }
  return uVar1;
}



