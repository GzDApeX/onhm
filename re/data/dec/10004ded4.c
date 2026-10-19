// ==== HandleLootState @ 10004ded4 ====

/* CGameSession::HandleLootState(INetPacket&) */

CGameSession * __thiscall CGameSession::HandleLootState(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  CGameSession *pCVar2;
  uint uVar3;
  ulong uVar4;
  undefined8 *puVar5;
  ulong unaff_x19;
  int unaff_w20;
  
  uVar4 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar4 + 8;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = *(ulong *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar4 = uVar1;
  }
  if (uVar4 + 4 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w20 = *(int *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar4 + 4;
  }
  uVar3 = (uint)(unaff_x19 >> 0x20);
  if (((uVar3 ^ 0xffffffff) & 0x40a) == 0) {
    this = (CGameSession *)
           ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,unaff_x19);
    if ((((this != (CGameSession *)0x0) && (*(int *)(this + 0x6e4) = unaff_w20, unaff_w20 == 2)) &&
        (DAT_100fdb5f0 == unaff_x19)) &&
       (((DAT_100fdb604 = 1, unaff_x19 != 0 && (DAT_100fdb5d8 == unaff_x19)) &&
        (DAT_100fdb605 != '\0')))) {
      DAT_100fdb5f0 = 0;
      for (puVar5 = DAT_100fdb550; puVar5 != (undefined8 *)0x0; puVar5 = (undefined8 *)*puVar5) {
        while ((ulong)puVar5[4] <= unaff_x19) {
          if (unaff_x19 <= (ulong)puVar5[4]) {
            if ((undefined8 **)puVar5 == &DAT_100fdb550) {
              DAT_100fdb5f0 = 0;
              DAT_100fdb604 = 1;
              return this;
            }
            if (*(char *)((long)puVar5 + 0x4b) != '\x01') {
              DAT_100fdb5f0 = 0;
              DAT_100fdb604 = 1;
              return this;
            }
            if (*(char *)((long)puVar5 + 0x4a) != '\0') {
              DAT_100fdb5f0 = 0;
              DAT_100fdb604 = 1;
              return this;
            }
            if (*(char *)(puVar5 + 9) != '\x01') {
              DAT_100fdb5f0 = 0;
              DAT_100fdb604 = 1;
              return this;
            }
            pCVar2 = (CGameSession *)PersonalLoot::Open(unaff_x19);
            return pCVar2;
          }
          puVar5 = (undefined8 *)puVar5[1];
          if (puVar5 == (undefined8 *)0x0) {
            DAT_100fdb5f0 = 0;
            DAT_100fdb604 = 1;
            return this;
          }
        }
      }
    }
  }
  else if ((((uVar3 ^ 0xffffffff) & 0x12) == 0) &&
          (this = (CGameSession *)
                  ObjectServer::GetStaticObject
                            (*(ObjectServer **)PTR_s_instance_100f7daa0,unaff_x19),
          this != (CGameSession *)0x0)) {
    *(int *)(this + 0x658) = unaff_w20;
  }
  return this;
}
