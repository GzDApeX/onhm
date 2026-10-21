// ==== HandleRequestCreatureQuestStatus @ 100025570 ====

/* CGameSession::HandleRequestCreatureQuestStatus(INetPacket&) */

CGameSession * __thiscall
CGameSession::HandleRequestCreatureQuestStatus(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  byte bVar2;
  undefined *puVar3;
  ulong uVar4;
  ulong unaff_x20;
  ulong unaff_x21;
  uint uVar5;
  uint uVar6;
  
  uVar1 = *(long *)(param_1 + 0x18) + 1;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    bVar2 = *(byte *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    puVar3 = PTR_s_instance_100f7daa0;
    uVar5 = (uint)bVar2;
    if (uVar5 != 0) {
      uVar6 = 0;
      do {
        uVar4 = *(ulong *)(param_1 + 0x18);
        uVar1 = uVar4 + 8;
        if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
          unaff_x21 = *(ulong *)(*(long *)(param_1 + 0x10) + uVar4);
          *(ulong *)(param_1 + 0x18) = uVar1;
          uVar4 = uVar1;
        }
        if (uVar4 + 4 <= *(ulong *)(param_1 + 0x28)) {
          unaff_x20 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar4);
          *(ulong *)(param_1 + 0x18) = uVar4 + 4;
        }
        if (((unaff_x21 ^ 0xffffffffffffffff) & 0xa00000000) == 0) {
          this = (CGameSession *)ObjectServer::GetUnit(*(ObjectServer **)puVar3,unaff_x21);
          if (this != (CGameSession *)0x0) {
LAB_1000255d4:
            this = (CGameSession *)(**(code **)(*(long *)this + 0x318))(this,unaff_x20);
          }
        }
        else if (unaff_x21 >> 0x20 == 0x12) {
          this = (CGameSession *)ObjectServer::GetStaticObject(*(ObjectServer **)puVar3,unaff_x21);
          if (this != (CGameSession *)0x0) goto LAB_1000255d4;
          this = (CGameSession *)0x0;
        }
        uVar6 = uVar6 + 1;
      } while (uVar6 < uVar5);
    }
  }
  return this;
}
