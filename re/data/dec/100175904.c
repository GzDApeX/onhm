// ==== GetMyThisRoundGainedArenaPoint @ 100175904 ====

/* CArena::GetMyThisRoundGainedArenaPoint() */

int __thiscall CArena::GetMyThisRoundGainedArenaPoint(CArena *this)

{
  long lVar1;
  short sVar2;
  ulong uVar3;
  CArena *pCVar4;
  
  lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar1 == 0) {
    sVar2 = 0;
  }
  else {
    uVar3 = (ulong)(byte)this[0x2d0];
    sVar2 = 0;
    if (uVar3 != 0) {
      pCVar4 = this + 0x2f0;
      do {
        if (*(long *)(lVar1 + 8) == *(long *)(pCVar4 + -0x18)) {
          sVar2 = *(short *)pCVar4;
          goto LAB_100175960;
        }
        pCVar4 = pCVar4 + 0x28;
        uVar3 = uVar3 - 1;
      } while (uVar3 != 0);
      sVar2 = 0;
    }
  }
LAB_100175960:
  return (int)sVar2;
}
