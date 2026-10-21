// ==== onClicked @ 1002258f4 ====

/* DlgGuildCreate::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgGuildCreate::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  undefined *puVar1;
  ulong uVar2;
  bool bVar3;
  uint uVar4;
  int iVar5;
  ulong uVar6;
  char *pcVar7;
  size_t sVar8;
  CDirtyWordMgr *this;
  undefined8 uVar9;
  character *pcVar10;
  long lVar11;
  ulong uVar12;
  ulong uVar13;
  char acStack_658 [256];
  wchar_t local_558 [256];
  char local_158 [256];
  long local_58;
  
  pcVar10 = (character *)(ulong)(uint)param_3;
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar6 = Guild_UI::gud_TextEditButton::onClick((gud_TextEditButton *)(param_1 + 0x270),pcVar10);
  if (pcVar10 == *(character **)(param_1 + 600)) {
    lVar11 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
    Guild_UI::gud_TextEditButton::OnOtherClickCallBack(param_1 + 0x270);
    pcVar7 = (char *)Guild_UI::gud_TextEditButton::GetText((gud_TextEditButton *)(param_1 + 0x270));
    uVar4 = _sprintf(local_158,pcVar7);
    uVar6 = (ulong)uVar4;
    if (local_158[0] == '\0') {
      if (lVar11 != 0) {
        iVar5 = 0x2091;
        goto LAB_100225aa8;
      }
    }
    else {
      sVar8 = _strlen(local_158);
      utf82unicode(local_158,local_558,0x100);
      uVar6 = sVar8 & 0xffffffff;
      if (uVar6 == 0) {
        bVar3 = false;
      }
      else {
        pcVar7 = local_158;
        do {
          uVar6 = uVar6 - 1;
          bVar3 = *pcVar7 == ' ';
          pcVar7 = pcVar7 + 1;
        } while (!bVar3 && uVar6 != 0);
      }
      uVar6 = _wcslen(local_558);
      puVar1 = PTR_s_instance_100f7dba8;
      if ((uVar6 & 0x3fffffffffffffff) != 0) {
        uVar2 = 1;
        uVar13 = 0;
        do {
          uVar12 = uVar2;
          uVar6 = TTFMgr::checkTTFChar(*(TTFMgr **)puVar1,local_558[uVar13]);
          if ((uVar6 & 1) == 0) goto LAB_100225aa0;
          uVar6 = _wcslen(local_558);
          uVar2 = (ulong)((int)uVar12 + 1);
          uVar13 = uVar12;
        } while (uVar12 < (ulong)((long)(uVar6 << 2) >> 2));
      }
      if (!bVar3) {
        this = (CDirtyWordMgr *)CDirtyWordMgr::Get();
        uVar6 = CDirtyWordMgr::FilterBadWord(this,local_158,acStack_658,0x100,true);
        if ((uVar6 & 1) == 0) {
          uVar6 = CGameSession::SendAddGuild
                            (*(CGameSession **)PTR_s_instance_100f7da70,local_158,
                             *(ulonglong *)(param_1 + 0x2d8));
          goto LAB_100225b04;
        }
      }
LAB_100225aa0:
      if (lVar11 != 0) {
        iVar5 = 0x2090;
LAB_100225aa8:
        uVar9 = CStringManager::GetString(iVar5);
        uVar6 = DlgMsgBox::ShowMsg(lVar11,uVar9,0,10,2,1,0,0,1,"","",0,0x10,DAT_100fe7ab0,
                                   DAT_100fe7ab0,0);
      }
    }
  }
  else if (pcVar10 == *(character **)(param_1 + 0x268)) {
    uVar6 = Guild_UI::gud_TextEditButton::OnOtherClickCallBack(param_1 + 0x270);
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
                    /* WARNING: Could not recover jumptable at 0x00010022599c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
      return;
    }
    goto LAB_100225b54;
  }
LAB_100225b04:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
LAB_100225b54:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(uVar6);
}
