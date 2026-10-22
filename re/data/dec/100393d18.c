// ==== Update @ 100393d18 ====

/* CRandDungeonDlg::Update(int, Player*) */

void CRandDungeonDlg::Update(int param_1,Player *param_2)

{
  bool bVar1;
  CRandDungeonDlg *this;
  long lVar2;
  float fVar3;
  float fVar4;
  
  this = (CRandDungeonDlg *)(ulong)(uint)param_1;
  UpdateJoinQueueBtnText(this);
  lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar2 != 0) {
    fVar3 = (float)NEON_ucvtf(*(undefined4 *)(*(long *)(lVar2 + 0x18) + 0x120));
    fVar4 = (float)NEON_ucvtf(*(undefined4 *)(*(long *)(lVar2 + 0x18) + 0x124));
    if ((fVar3 < fVar4) || ((*(uint *)(this + 0x1cc) & 0xfffffffd) == 0)) {
      bVar1 = true;
    }
    else {
      bVar1 = IGM::s_randDungeon != 0;
    }
    FUN_10030aed4(this + 0x150,bVar1);
    return;
  }
  return;
}
