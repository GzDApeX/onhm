// ==== HandlePlayerFirstPushToWorld @ 100020f88 ====

/* CGameSession::HandlePlayerFirstPushToWorld(INetPacket&) */

void __thiscall CGameSession::HandlePlayerFirstPushToWorld(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  byte bVar2;
  undefined *puVar3;
  bool bVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  
  puVar3 = PTR_s_instance_100f7db88;
  pcVar6 = *(char **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x110) + 0x58);
  if (pcVar6 == (char *)0x0) {
    return;
  }
  GS_GamePlay::TraceAuthorityState(pcVar6,0xc9004d);
  GS_GamePlay::CompleteDelayedAuthorityRelocation(pcVar6);
  if ((*(long *)PTR_s_instance_100f7db78 != 0) && (*(int *)(pcVar6 + 8) == 3)) {
    pcVar7 = *(char **)(*(long *)puVar3 + 0x158);
    iVar5 = _strcmp(pcVar7,"pvp_eristar_ruin");
    if ((iVar5 == 0) ||
       (((iVar5 = _strcmp(pcVar7,"pvp_on_street"), iVar5 == 0 ||
         (iVar5 = _strcmp(pcVar7,"pvp_west_wood"), iVar5 == 0)) ||
        (iVar5 = _strcmp(pcVar7,"pvp_ringofmerciless"), iVar5 == 0)))) {
      bVar4 = false;
    }
    else {
      iVar5 = _strcmp(pcVar7,"pvp_arenaofcourage");
      bVar4 = iVar5 != 0;
    }
    uVar1 = *(long *)(param_1 + 0x18) + 1;
    if (*(ulong *)(param_1 + 0x28) < uVar1) {
      if (!bVar4) goto LAB_1000210c4;
    }
    else {
      bVar2 = *(byte *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
      *(ulong *)(param_1 + 0x18) = uVar1;
      if (!bVar4 && (bVar2 & 1) == 0) goto LAB_1000210c4;
    }
    GS_GamePlay::EnableClientControl(pcVar6);
  }
LAB_1000210c4:
  GS_GamePlay::TraceAuthorityState(pcVar6,0xc900e4);
  return;
}
