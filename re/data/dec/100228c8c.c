// ==== onClicked @ 100228c8c ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgGuildList::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgGuildList::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  ulong uVar1;
  ulong uVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  long lVar7;
  long lVar8;
  char *pcVar9;
  undefined8 *puVar10;
  char *pcVar11;
  size_t sVar12;
  undefined8 ****ppppuVar13;
  GMember_Info_Client *pGVar14;
  character *pcVar15;
  DlgGuildInteractor *this;
  long *plVar16;
  undefined8 ***local_188;
  undefined8 uStack_180;
  long local_178;
  undefined8 ***local_170;
  size_t sStack_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  long local_68;
  
  puVar3 = PTR_s_instance_100f7dbe0;
  pcVar15 = (character *)(ulong)(uint)param_3;
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (pcVar15 == *(character **)(param_1 + 600)) {
    param_1[0x64b0] = param_1[0x64b0] ^ 1;
    SortWithName((DlgGuildList *)param_1);
LAB_100228f5c:
    iVar4 = *(int *)(param_1 + 0x644c);
    if (iVar4 != -1) {
      ScrollCycle::DeSelectElement(*(ScrollCycle **)(param_1 + 0x228),iVar4);
    }
    iVar5 = ScrollCycle::onClicked(*(char **)(param_1 + 0x228),param_2,param_3,param_4);
    *(int *)(param_1 + 0x644c) = iVar5;
    this = *(DlgGuildInteractor **)(*(long *)(param_1 + 0x60) + 0x4f8);
    if (iVar5 == iVar4) {
      if (this != (DlgGuildInteractor *)0x0) {
        (**(code **)(*(long *)this + 0x88))(this,0,1);
        Guild_UI::gud_MemberInfo::SetDefaultInfo((gud_MemberInfo *)(param_1 + 0x2a0));
        param_1[0x644c] = -1;
        param_1[0x644d] = -1;
        param_1[0x644e] = -1;
        param_1[0x644f] = -1;
      }
    }
    else if (iVar5 != -1) {
      uVar6 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(param_1 + 0x228),iVar5);
      if ((int)uVar6 < 0) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
          Guild_UI::gud_MemberInfo::SetDefaultInfo((gud_MemberInfo *)(param_1 + 0x2a0));
          return;
        }
        goto LAB_1002291e0;
      }
      ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
      pGVar14 = (GMember_Info_Client *)(param_1 + (ulong)uVar6 * 0x58 + 0x2c8);
      puVar10 = operator_new(0x20);
      *puVar10 = &PTR_FUN_100e82a90;
      puVar10[1] = CallbackOnInteractiveClose;
      puVar10[2] = 0;
      puVar10[3] = param_1;
      *(undefined8 **)(this + 0x300) = puVar10;
      DlgGuildInteractor::SetMemberInfo(this,pGVar14);
      (**(code **)(*(long *)this + 0x88))(this,1,1);
      if (param_1[(ulong)uVar6 * 0x58 + 0x304] == '\x01') {
        pcVar11 = (char *)ZoneMgr::GetCurTopZoneNameFromMap
                                    (*(ZoneMgr **)PTR_s_instance_100f7dbc0,
                                     (uint)*(ushort *)(param_1 + (ulong)uVar6 * 0x58 + 0x2fe),
                                     *(float *)(param_1 + (ulong)uVar6 * 0x58 + 0x310),
                                     *(float *)(param_1 + (ulong)uVar6 * 0x58 + 0x318));
        pcVar9 = "";
        if (pcVar11 != (char *)0x0) {
          pcVar9 = pcVar11;
        }
        sVar12 = _strlen(pcVar9);
        if (0x7ffffffffffffff6 < sVar12) {
                    /* WARNING: Subroutine does not return */
          FUN_100009bf0();
        }
        if (sVar12 < 0x17) {
          local_160 = CONCAT17((char)sVar12,(undefined7)local_160);
          ppppuVar13 = &local_170;
        }
        else {
          uVar1 = (sVar12 & 0x7ffffffffffffff8) + 8;
          uVar2 = 0x19;
          if (uVar1 != 0x18) {
            uVar2 = uVar1;
          }
          ppppuVar13 = operator_new(uVar2);
          local_160 = uVar2 | 0x8000000000000000;
          local_170 = ppppuVar13;
          sStack_168 = sVar12;
        }
        _memmove(ppppuVar13,pcVar9,sVar12);
        *(undefined1 *)((long)ppppuVar13 + sVar12) = 0;
        if (param_1[(ulong)uVar6 * 0x58 + 0x2df] < '\0') {
          pGVar14 = *(GMember_Info_Client **)pGVar14;
        }
        Guild_UI::gud_MemberInfo::SetOnLineInfo
                  (param_1 + 0x2a0,(int)pGVar14,
                   (char *)(ulong)(byte)param_1[(ulong)uVar6 * 0x58 + 0x305]);
        ppppuVar13 = (undefined8 ****)local_170;
        if ((long)local_160 < 0) {
LAB_1002291a4:
          operator_delete(ppppuVar13);
        }
      }
      else {
        uStack_148 = 0;
        local_150 = 0;
        uStack_138 = 0;
        uStack_140 = 0;
        sStack_168 = 0;
        local_170 = (undefined8 ****)0x0;
        uStack_158 = 0;
        local_160 = 0;
        if (param_1[(ulong)uVar6 * 0x58 + 0x2df] < '\0') {
          pGVar14 = *(GMember_Info_Client **)pGVar14;
        }
        Guild_UI::gud_MemberInfo::SetOffLineInfo
                  (param_1 + 0x2a0,(char *)pGVar14,(int)&local_170,
                   (char *)(ulong)(byte)param_1[(ulong)uVar6 * 0x58 + 0x305]);
      }
    }
  }
  else {
    if (pcVar15 == *(character **)(param_1 + 0x260)) {
      param_1[0x64b1] = param_1[0x64b1] ^ 1;
      SortWithLevel((DlgGuildList *)param_1);
      goto LAB_100228f5c;
    }
    if (pcVar15 == *(character **)(param_1 + 0x268)) {
      param_1[0x64b2] = param_1[0x64b2] ^ 1;
      SortWithClass((DlgGuildList *)param_1);
      goto LAB_100228f5c;
    }
    if (pcVar15 == *(character **)(param_1 + 0x270)) {
      param_1[0x64b3] = param_1[0x64b3] ^ 1;
      SortWithRank((DlgGuildList *)param_1);
      goto LAB_100228f5c;
    }
    if (pcVar15 == *(character **)(param_1 + 0x290)) {
      lVar7 = ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(param_1 + 0x230),*(character **)(param_1 + 0x290));
      if ((*(long *)(lVar7 + 0x88) == 0) || ((*(byte *)(*(long *)(lVar7 + 0x88) + 0x103) & 1) == 0))
      {
        (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
        plVar16 = *(long **)(*(long *)(param_1 + 0x60) + 0x4f0);
        if ((plVar16 != (long *)0x0) &&
           (iVar4 = (**(code **)(*plVar16 + 0xa0))(plVar16), iVar4 != 0)) {
          (**(code **)(*plVar16 + 0x88))(plVar16,0,1);
        }
        plVar16 = *(long **)(*(long *)(param_1 + 0x60) + 0x4f8);
        if ((plVar16 != (long *)0x0) &&
           (iVar4 = (**(code **)(*plVar16 + 0xa0))(plVar16), iVar4 != 0)) {
          (**(code **)(*plVar16 + 0x88))(plVar16,0,1);
        }
        plVar16 = *(long **)(*(long *)(param_1 + 0x60) + 0x4f0);
        if (plVar16 != (long *)0x0) {
          (**(code **)(*plVar16 + 0x88))(plVar16,1,1);
        }
      }
      goto LAB_100228f5c;
    }
    if (pcVar15 != *(character **)(param_1 + 0x298)) goto LAB_100228f5c;
    if (*(int *)(lVar7 + 0x2b40) != 0) {
      lVar8 = ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(param_1 + 0x230),*(character **)(param_1 + 0x298));
      if (((*(long *)(lVar8 + 0x88) != 0) && ((*(byte *)(*(long *)(lVar8 + 0x88) + 0x103) & 1) != 0)
          ) || (lVar8 = *(long *)(*(long *)(param_1 + 0x60) + 0x3c8), lVar8 == 0))
      goto LAB_1002291a8;
      local_188 = (undefined8 ****)0x0;
      uStack_180 = 0;
      local_178 = 0;
      GetHtmlString(lVar7 + 0x2b48,&local_188,0,_DAT_100fe7cf4);
      pcVar9 = (char *)CStringManager::GetString(0x348);
      ppppuVar13 = (undefined8 ****)local_188;
      if (-1 < local_178) {
        ppppuVar13 = &local_188;
      }
      _snprintf((char *)&local_170,0x100,pcVar9);
      puVar10 = operator_new(0x10);
      *puVar10 = &PTR_FUN_100e75ff0;
      puVar10[1] = QuitGuildQuestion;
      DlgMsgBox::ShowMsg(lVar8,&local_170,puVar10,6,2,0,0,0,
                         CONCAT62((uint6)((ulong)ppppuVar13 >> 0x10) & 0xffffffffff00,1),"","",0,
                         0x10,DAT_100fe7cf0,DAT_100fe7cf0,0);
      ppppuVar13 = (undefined8 ****)local_188;
      if (-1 < local_178) goto LAB_1002291a8;
      goto LAB_1002291a4;
    }
  }
LAB_1002291a8:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
LAB_1002291e0:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
