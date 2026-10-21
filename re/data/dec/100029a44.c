// ==== HandleRandDungeonSelProf @ 100029a44 ====

/* CGameSession::HandleRandDungeonSelProf(INetPacket&) */

void __thiscall CGameSession::HandleRandDungeonSelProf(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  ulong uVar3;
  ulong unaff_x19;
  ulong unaff_x20;
  
  if (*(long *)PTR_s_instance_100f7db78 == 0) {
    SendRandDungeonSelProfResp(*(CGameSession **)PTR_s_instance_100f7da70,0,false);
    return;
  }
  uVar3 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar3 + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar3 + 8;
    uVar3 = uVar1;
    uVar1 = uVar2;
  }
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x20 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  CRandDungeon::SetState((CRandDungeon *)&IGM::s_randDungeon,0);
  CRandDungeon::SetType((CRandDungeon *)&IGM::s_randDungeon,unaff_x19,unaff_x20);
  CRandDungeon::ShowMsgBox((CRandDungeon *)&IGM::s_randDungeon,3,1);
  return;
}
