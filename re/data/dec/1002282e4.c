// ==== SetGuildMemberList @ 1002282e4 ====

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgGuildList::SetGuildMemberList(int) */

void __thiscall DlgGuildList::SetGuildMemberList(DlgGuildList *this,int param_1)

{
  ulong uVar1;
  string *psVar2;
  int *piVar3;
  long lVar4;
  ulong uVar5;
  int iVar6;
  bool bVar7;
  bool bVar8;
  long lVar9;
  size_t sVar10;
  undefined8 *******pppppppuVar11;
  ButtonUnit *pBVar12;
  long *plVar13;
  undefined8 in_x6;
  undefined8 in_x7;
  int iVar14;
  int iVar15;
  long lVar16;
  long lVar17;
  undefined8 uVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  undefined8 *******pppppppuVar22;
  undefined8 *******local_138;
  undefined8 uStack_130;
  long local_128;
  undefined8 *******local_120;
  size_t sStack_118;
  undefined8 local_110;
  undefined8 *******local_108;
  size_t sStack_100;
  undefined8 local_f8;
  char acStack_f0 [128];
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  this[0x6454] = (DlgGuildList)0x0;
  ScrollCycle::Reset(*(ScrollCycle **)(this + 0x228));
  ClearMemberInfo(this);
  this[0x6455] = (DlgGuildList)0x0;
  *(undefined4 *)(this + 0x6450) = 0;
  ScrollCycle::SetItems(*(ScrollCycle **)(this + 0x228),param_1);
  lVar9 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar9 != 0) {
    iVar15 = *(int *)(lVar9 + 0x7eb0);
    *(int *)(this + 0x6448) = iVar15;
    if (iVar15 < 1) {
      iVar15 = 0;
      bVar7 = false;
    }
    else {
      lVar17 = 0;
      lVar16 = 0;
      bVar7 = false;
      iVar15 = 0;
      iVar14 = 0;
      do {
        psVar2 = (string *)(lVar9 + 0x2c30 + lVar17);
        std::string::operator=((string *)(this + lVar17 + 0x2c8),psVar2);
        std::string::operator=
                  ((string *)(this + lVar17 + 0x2e0),(string *)(lVar9 + 0x2c48 + lVar17));
        piVar3 = (int *)(lVar9 + 0x2c60 + lVar17);
        uVar19 = *(undefined8 *)(piVar3 + 2);
        uVar18 = *(undefined8 *)piVar3;
        uVar21 = *(undefined8 *)(piVar3 + 6);
        uVar20 = *(undefined8 *)(piVar3 + 4);
        *(int *)(this + lVar17 + 0x318) = piVar3[8];
        *(undefined8 *)(this + lVar17 + 0x300) = uVar19;
        *(undefined8 *)(this + lVar17 + 0x2f8) = uVar18;
        *(undefined8 *)(this + lVar17 + 0x310) = uVar21;
        *(undefined8 *)(this + lVar17 + 0x308) = uVar20;
        bVar8 = *(char *)(lVar9 + 0x2c6c + lVar17) == '\x01';
        iVar6 = iVar14;
        if (bVar8) {
          iVar6 = iVar15;
        }
        lVar4 = 0x5cc8;
        if (bVar8) {
          lVar4 = 0x5548;
          iVar15 = iVar15 + 1;
        }
        else {
          iVar14 = iVar14 + 1;
        }
        *(string **)(this + (long)iVar6 * 8 + lVar4) = psVar2;
        if (*(int *)(lVar9 + lVar17 + 0x2c70) == *(int *)(lVar9 + 8)) {
          std::string::operator=((string *)(this + 0x6458),psVar2);
          std::string::operator=((string *)(this + 0x6470),(string *)(lVar9 + 0x2c48 + lVar17));
          uVar19 = *(undefined8 *)(piVar3 + 2);
          uVar18 = *(undefined8 *)piVar3;
          uVar21 = *(undefined8 *)(piVar3 + 6);
          uVar20 = *(undefined8 *)(piVar3 + 4);
          *(int *)(this + 0x64a8) = piVar3[8];
          *(undefined8 *)(this + 0x6490) = uVar19;
          *(undefined8 *)(this + 0x6488) = uVar18;
          *(undefined8 *)(this + 0x64a0) = uVar21;
          *(undefined8 *)(this + 0x6498) = uVar20;
          iVar6 = *piVar3;
          if (iVar6 == 0) {
            this[0x6455] = (DlgGuildList)0x1;
          }
          bVar7 = (bool)(iVar6 == 1 | bVar7);
        }
        lVar16 = lVar16 + 1;
        lVar17 = lVar17 + 0x58;
      } while (lVar16 < *(int *)(lVar9 + 0x7eb0));
    }
    *(int *)(this + 0x6450) = iVar15;
    plVar13 = (long *)(lVar9 + 0x2b48);
    if (*(char *)(lVar9 + 0x2b5f) < '\0') {
      plVar13 = (long *)*plVar13;
    }
    BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x60),*(undefined8 *)(this + 0x2a8),plVar13,0,0,0);
    _sprintf(acStack_f0,"/ %d");
    sVar10 = _strlen(acStack_f0);
    if (0x7ffffffffffffff6 < sVar10) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar10 < 0x17) {
      local_f8 = CONCAT17((char)sVar10,(undefined7)local_f8);
      pppppppuVar11 = &local_108;
    }
    else {
      uVar1 = (sVar10 & 0x7ffffffffffffff8) + 8;
      uVar5 = 0x19;
      if (uVar1 != 0x18) {
        uVar5 = uVar1;
      }
      pppppppuVar11 = operator_new(uVar5);
      local_f8 = uVar5 | 0x8000000000000000;
      local_108 = pppppppuVar11;
      sStack_100 = sVar10;
    }
    _memcpy(pppppppuVar11,acStack_f0,sVar10);
    *(undefined1 *)((long)pppppppuVar11 + sVar10) = 0;
    _sprintf(acStack_f0,"%d ");
    sVar10 = _strlen(acStack_f0);
    if (0x7ffffffffffffff6 < sVar10) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar10 < 0x17) {
      local_110 = CONCAT17((char)sVar10,(undefined7)local_110);
      pppppppuVar11 = &local_120;
    }
    else {
      uVar1 = (sVar10 & 0x7ffffffffffffff8) + 8;
      uVar5 = 0x19;
      if (uVar1 != 0x18) {
        uVar5 = uVar1;
      }
      pppppppuVar11 = operator_new(uVar5);
      local_110 = uVar5 | 0x8000000000000000;
      local_120 = pppppppuVar11;
      sStack_118 = sVar10;
    }
    _memcpy(pppppppuVar11,acStack_f0,sVar10);
    *(undefined1 *)((long)pppppppuVar11 + sVar10) = 0;
    local_138 = (undefined8 *******)0x0;
    uStack_130 = 0;
    local_128 = 0;
    GetHtmlString(&local_120,&local_138,0,_DAT_100fe7cf4);
    pppppppuVar11 = local_138;
    if (-1 < local_128) {
      pppppppuVar11 = &local_138;
    }
    pppppppuVar22 = local_108;
    if (-1 < (long)local_f8) {
      pppppppuVar22 = &local_108;
    }
    _sprintf(acStack_f0,"%s%s");
    BaseMenu::SetSWFText
              (*(BaseMenu **)(this + 0x60),*(undefined8 *)(this + 0x2b0),acStack_f0,0,0,0,in_x6,
               in_x7,pppppppuVar11,pppppppuVar22);
    pBVar12 = (ButtonUnit *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x298));
    ButtonUnit::EnableButton(pBVar12,(bool)(((byte)this[0x6455] ^ 0xff) & 1));
    pBVar12 = (ButtonUnit *)
              ButtonUnitGroup::GetButton
                        ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x290));
    ButtonUnit::EnableButton(pBVar12,(bool)this[0x6455]);
    if (bVar7) {
      pBVar12 = (ButtonUnit *)
                ButtonUnitGroup::GetButton
                          ((ButtonUnitGroup *)(this + 0x230),*(character **)(this + 0x290));
      ButtonUnit::EnableButton(pBVar12,true);
    }
    if (*(DlgGuildManage **)(*(long *)(this + 0x60) + 0x4f0) != (DlgGuildManage *)0x0) {
      DlgGuildManage::SetInfo(*(DlgGuildManage **)(*(long *)(this + 0x60) + 0x4f0));
    }
    this[0x64b0] = (DlgGuildList)0x1;
    SortWithName(this);
    Guild_UI::gud_MemberInfo::SetDefaultInfo((gud_MemberInfo *)(this + 0x2a0));
    if (-1 < *(int *)(this + 0x644c)) {
      ScrollCycle::DeSelectElement(*(ScrollCycle **)(this + 0x228),*(int *)(this + 0x644c));
    }
    *(undefined4 *)(this + 0x644c) = 0xffffffff;
    if (local_128 < 0) {
      operator_delete(local_138);
    }
    if ((long)local_110 < 0) {
      operator_delete(local_120);
    }
    if ((long)local_f8 < 0) {
      operator_delete(local_108);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_70) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
