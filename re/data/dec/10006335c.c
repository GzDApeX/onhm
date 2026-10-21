// ==== UpdateArenaReadyState @ 10006335c ====

/* CGameSession::UpdateArenaReadyState(int) */

void __thiscall CGameSession::UpdateArenaReadyState(CGameSession *this,int param_1)

{
  uint uVar1;
  int iVar2;
  long lVar3;
  
  if (this[0x5f0] == (CGameSession)0x1) {
    if ((*(long *)(this + 0x5c0) == 0) ||
       (lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar3 == 0)) {
      *(undefined2 *)(this + 0x5f0) = 0;
      *(undefined8 *)(this + 0x5fc) = 0;
      *(undefined8 *)(this + 0x5f4) = 0;
    }
    else {
      if (param_1 < 1) {
        if (this[0x5f0] == (CGameSession)0x0) {
          return;
        }
      }
      else {
        if (this[0x5f0] == (CGameSession)0x0) {
          return;
        }
        uVar1 = *(uint *)(this + 0x600);
        if (uVar1 != 0) {
          iVar2 = 0;
          if ((uint)param_1 <= uVar1) {
            iVar2 = uVar1 - param_1;
          }
          *(int *)(this + 0x600) = iVar2;
        }
      }
      if (((((((byte)this[0x5f1] & 1) == 0) && (*(int *)(this + 0x600) != 0)) &&
           (iVar2 = CClientSession::IsConnectionOk((CClientSession *)this), iVar2 != 0)) &&
          ((((*(long *)(this + 0x116e8) == 0 &&
             (lVar3 = *(long *)PTR_s_instance_100f7db88, lVar3 != 0)) &&
            ((iVar2 = Game::IsInGame(), iVar2 != 0 &&
             (((*(byte *)(lVar3 + 0x198) & 1) == 0 && ((*(byte *)(lVar3 + 0x19a) & 1) == 0)))))) &&
           ((*(byte *)(lVar3 + 0x19c) & 1) == 0)))) &&
         (((((*(byte *)(lVar3 + 0x19d) & 1) == 0 && (*(long *)(lVar3 + 0x110) != 0)) &&
           (lVar3 = *(long *)(*(long *)(lVar3 + 0x110) + 0x58), lVar3 != 0)) &&
          ((lVar3 = ___dynamic_cast(lVar3,&GameState::typeinfo,&GS_GamePlay::typeinfo,0), lVar3 != 0
           && (*(int *)(lVar3 + 8) == 4)))))) {
        SendArenaReadyResponse(this,*(undefined4 *)(this + 0x5f4),*(undefined8 *)(this + 0x5f8));
        this[0x5f1] = (CGameSession)0x1;
      }
    }
  }
  return;
}
