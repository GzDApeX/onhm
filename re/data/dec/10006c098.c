// ==== HandleTalentPreset @ 10006c098 ====

/* WARNING: Removing unreachable block (ram,0x00010006c18c) */
/* CGameSession::HandleTalentPreset(INetPacket&) */

void __thiscall CGameSession::HandleTalentPreset(CGameSession *this,INetPacket *param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  long lVar4;
  void *local_88;
  undefined8 uStack_80;
  long local_78;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  undefined8 local_40;
  void *pvStack_38;
  void *local_30;
  undefined8 uStack_28;
  
  pvStack_38 = (void *)0x0;
  local_40 = 0;
  uStack_28 = 0;
  local_30 = (void *)0x0;
  uStack_58 = 0;
  local_60 = 0;
  uStack_48 = 0;
  uStack_50 = 0;
  uStack_68 = 0;
  local_70 = 0;
  lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (((lVar4 != 0) && (lVar4 == *(long *)(this + 0x5c0))) &&
     (iVar2 = FUN_10006c1e0(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18),
                            *(long *)(param_1 + 0x28) - *(long *)(param_1 + 0x18),&local_70),
     iVar2 != 0)) {
    uVar3 = FUN_10006c818(this + 0x400,&local_70,*(undefined4 *)(lVar4 + 8));
    uVar1 = 0;
    if ((int)uStack_58 == 0) {
      uVar1 = uVar3;
    }
    if ((((uVar1 & 1) != 0) && (((byte)this[0x42b] & 1) == 0)) && (((byte)this[0x428] & 1) == 0)) {
      local_88 = (void *)0x0;
      uStack_80 = 0;
      local_78 = 0;
      RequestTalentPreset(this,0,0,(string *)&local_88);
      if (local_78 < 0) {
        operator_delete(local_88);
      }
    }
  }
  if (pvStack_38 != (void *)0x0) {
    for (; pvStack_38 != local_30; local_30 = (void *)((long)local_30 + -0x28)) {
    }
    local_30 = pvStack_38;
    operator_delete(pvStack_38);
  }
  return;
}
