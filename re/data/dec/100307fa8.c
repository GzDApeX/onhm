// ==== onClicked @ 100307fa8 ====

/* DlgTeam::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgTeam::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  char *pcVar1;
  undefined *puVar2;
  undefined *puVar3;
  char *pcVar4;
  bool bVar5;
  int iVar6;
  long *plVar7;
  ulong uVar8;
  Unit *this;
  character *pcVar9;
  character *pcVar10;
  character *pcVar11;
  char *pcVar12;
  char *pcVar13;
  ulonglong uVar14;
  long lVar15;
  
  puVar3 = PTR_s_instance_100f7dbe0;
  pcVar10 = (character *)(ulong)(uint)param_3;
  plVar7 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  uVar14 = plVar7[0xa1];
  if (pcVar10 == (character *)0x0) {
LAB_1003080dc:
    lVar15 = trimString((char *)param_2,'.');
    iVar6 = _strcmp((char *)param_2,"operation");
    if (iVar6 == 0) {
      if (*(char *)(lVar15 + 3) == '3') {
        if (*(int *)(param_1 + 0x2f8) == 2) {
          CGameSession::SendRemoveMember(*(CGameSession **)PTR_s_instance_100f7da70,uVar14);
        }
        else if (*(int *)(param_1 + 0x2f8) == 1) {
          CGameSession::SendTeamInvite(*(CGameSession **)PTR_s_instance_100f7da70,uVar14);
        }
      }
      else if (*(char *)(lVar15 + 3) == '1') {
        this = (Unit *)ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
        lVar15 = Unit::GetTarget(this);
        if ((lVar15 != 0) && (((**(uint **)(lVar15 + 0x18) ^ 0xffffffff) & 0x20a) == 0)) {
          plVar7 = (long *)(lVar15 + 0x1d8);
          if (*(char *)(lVar15 + 0x1ef) < '\0') {
            plVar7 = (long *)*plVar7;
          }
          DlgChatText::BeginInput
                    (*(DlgChatText **)(*(long *)PTR_s_instance_100f7db78 + 0x290),2,
                     *(undefined8 *)(lVar15 + 8),plVar7,0);
        }
      }
      *(undefined1 *)(*(long *)(param_1 + 0x260) + 0x103) = 0;
    }
  }
  else {
    pcVar1 = param_1 + 0x298;
    pcVar9 = *(character **)(param_1 + 0x280);
    if (((pcVar9 == (character *)0x0) ||
        (uVar8 = IsCharacterOrDescendant(pcVar10,pcVar9), (uVar8 & 1) == 0)) &&
       ((*(character **)pcVar1 == (character *)0x0 ||
        (uVar8 = IsCharacterOrDescendant(pcVar10,*(character **)pcVar1), (uVar8 & 1) == 0)))) {
      if (((*(character **)(param_1 + 0x288) == (character *)0x0) ||
          (uVar8 = IsCharacterOrDescendant(pcVar10,*(character **)(param_1 + 0x288)),
          (uVar8 & 1) == 0)) &&
         ((*(character **)(param_1 + 0x2a0) == (character *)0x0 ||
          (uVar8 = IsCharacterOrDescendant(pcVar10,*(character **)(param_1 + 0x2a0)),
          (uVar8 & 1) == 0)))) {
        if (((*(character **)(param_1 + 0x290) == (character *)0x0) ||
            (uVar8 = IsCharacterOrDescendant(pcVar10,*(character **)(param_1 + 0x290)),
            (uVar8 & 1) == 0)) &&
           ((*(character **)(param_1 + 0x2a8) == (character *)0x0 ||
            (iVar6 = IsCharacterOrDescendant(pcVar10,*(character **)(param_1 + 0x2a8)), iVar6 == 0))
           )) goto LAB_1003080dc;
        lVar15 = 2;
      }
      else {
        lVar15 = 1;
      }
    }
    else {
      lVar15 = 0;
    }
    puVar2 = PTR_s_instance_100f7db78;
    pcVar12 = *(char **)(param_1 + 0x2b0);
    if (pcVar12 != param_1 + 0x2b8) {
      pcVar9 = *(character **)(param_1 + 0x280 + lVar15 * 8);
      do {
        if (*(character **)(pcVar12 + 0x28) == pcVar9) {
          uVar14 = *(ulonglong *)(pcVar12 + 0x20);
          if (uVar14 == 0) {
            return;
          }
          if (pcVar9 == (character *)0x0) {
            pcVar9 = (character *)0x0;
            pcVar11 = *(character **)(pcVar1 + lVar15 * 8);
          }
          else {
            pcVar9 = (character *)
                     RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),
                                    "btnspeakingicon",pcVar9);
            pcVar11 = *(character **)(pcVar1 + lVar15 * 8);
          }
          if (pcVar11 == (character *)0x0) {
            pcVar11 = (character *)0x0;
          }
          else {
            pcVar11 = (character *)
                      RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnspeakingicon",
                                     pcVar11);
          }
          if ((pcVar9 != (character *)0x0) &&
             (uVar8 = IsCharacterOrDescendant(pcVar10,pcVar9), (uVar8 & 1) != 0)) {
            return;
          }
          if ((pcVar11 != (character *)0x0) &&
             (uVar8 = IsCharacterOrDescendant(pcVar10,pcVar11), (uVar8 & 1) != 0)) {
            return;
          }
          lVar15 = ObjectMgr::GetUnit(*(ObjectMgr **)puVar3,uVar14);
          if ((lVar15 == 0) &&
             (lVar15 = ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar14),
             lVar15 == 0)) {
            return;
          }
                    /* WARNING: Could not recover jumptable at 0x000100308274. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (**(code **)(*plVar7 + 0x200))(plVar7,lVar15);
          return;
        }
        pcVar13 = pcVar12;
        pcVar4 = *(char **)(pcVar12 + 8);
        if (*(char **)(pcVar12 + 8) == (char *)0x0) {
          do {
            pcVar12 = *(char **)(pcVar13 + 0x10);
            bVar5 = pcVar13 != *(char **)pcVar12;
            pcVar13 = pcVar12;
          } while (bVar5);
        }
        else {
          do {
            pcVar12 = pcVar4;
            pcVar4 = *(char **)pcVar12;
          } while (*(char **)pcVar12 != (char *)0x0);
        }
      } while (pcVar12 != param_1 + 0x2b8);
    }
  }
  return;
}
