// ==== OnArenaServerState @ 10006333c ====

/* CGameSession::OnArenaServerState(unsigned int) */

void __thiscall CGameSession::OnArenaServerState(CGameSession *this,uint param_1)

{
  if (param_1 - 4 < 0xfffffffe) {
    *(undefined2 *)(this + 0x5f0) = 0;
    *(undefined8 *)(this + 0x5fc) = 0;
    *(undefined8 *)(this + 0x5f4) = 0;
  }
  return;
}
