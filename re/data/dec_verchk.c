// ==== FUN_10007faf4 @ 10007faf4 ====

undefined4 FUN_10007faf4(long param_1,long *param_2,int param_3,uint param_4)

{
  long *plVar1;
  ulong uVar2;
  byte bVar3;
  char cVar4;
  bool bVar5;
  ulong uVar6;
  longlong lVar7;
  int iVar8;
  size_t sVar9;
  byte *****pppppbVar10;
  int *piVar11;
  longlong lVar12;
  undefined4 uVar13;
  long *plVar14;
  ulong uVar15;
  byte *****pppppbVar16;
  char *pcVar17;
  long *plVar18;
  long lVar19;
  byte ****local_98;
  ulong uStack_90;
  undefined8 local_88;
  longlong local_80;
  long lStack_78;
  long local_70;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  cVar4 = *(char *)((long)param_2 + 0x17);
  if (cVar4 < '\0') {
    if (((param_2[1] == 5) && (*(int *)*param_2 == 0x61636f6c && (char)((int *)*param_2)[1] == 'l'))
       || ((param_2[1] == 8 && (*(long *)*param_2 == 0x635f63696c627570)))) goto LAB_10007fc60;
    if (param_2[1] != 8) goto LAB_10007fc20;
    param_2 = (long *)*param_2;
LAB_10007fbcc:
    uVar13 = 0;
    if ((((int)param_4 < 1) || (param_3 < 1)) || (*param_2 != 0x625f63696c627570))
    goto LAB_10007fc24;
LAB_10007fc74:
    lVar19 = 0;
    plVar1 = (long *)(param_1 + 8);
    local_80 = 0;
    lStack_78 = 0;
    local_70 = 0;
    do {
      pcVar17 = (&PTR_s_min_version_code_100e71508)[lVar19];
      sVar9 = _strlen(pcVar17);
      if (0x7ffffffffffffff6 < sVar9) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar9 < 0x17) {
        local_88 = CONCAT17((char)sVar9,(undefined7)local_88);
        pppppbVar10 = &local_98;
      }
      else {
        uVar15 = (sVar9 & 0x7ffffffffffffff8) + 8;
        uVar2 = 0x19;
        if (uVar15 != 0x18) {
          uVar2 = uVar15;
        }
        pppppbVar10 = operator_new(uVar2);
        local_88 = uVar2 | 0x8000000000000000;
        local_98 = (byte ****)pppppbVar10;
        uStack_90 = sVar9;
      }
      _memmove(pppppbVar10,pcVar17,sVar9);
      *(byte *)((long)pppppbVar10 + sVar9) = 0;
      uVar15 = local_88;
      plVar14 = (long *)*plVar1;
      plVar18 = plVar1;
      if (plVar14 != (long *)0x0) {
        uVar2 = uStack_90;
        pppppbVar10 = (byte *****)local_98;
        if (-1 < (long)local_88) {
          uVar2 = local_88 >> 0x38;
          pppppbVar10 = &local_98;
        }
        do {
          while( true ) {
            plVar18 = (long *)plVar14[4];
            uVar6 = plVar14[5];
            if (-1 < (char)*(byte *)((long)plVar14 + 0x37)) {
              plVar18 = plVar14 + 4;
              uVar6 = (ulong)*(byte *)((long)plVar14 + 0x37);
            }
            sVar9 = uVar6;
            if (uVar2 <= uVar6) {
              sVar9 = uVar2;
            }
            iVar8 = _memcmp(pppppbVar10,plVar18,sVar9);
            bVar5 = uVar2 < uVar6;
            if (iVar8 != 0) {
              bVar5 = iVar8 < 0;
            }
            if (bVar5) break;
            iVar8 = _memcmp(plVar18,pppppbVar10,sVar9);
            bVar5 = uVar6 < uVar2;
            if (iVar8 != 0) {
              bVar5 = iVar8 < 0;
            }
            plVar18 = plVar14;
            if ((!bVar5) || (plVar14 = (long *)plVar14[1], plVar18 = plVar1, plVar14 == (long *)0x0)
               ) goto LAB_10007fdd8;
          }
          plVar14 = (long *)*plVar14;
          plVar18 = plVar1;
        } while (plVar14 != (long *)0x0);
      }
LAB_10007fdd8:
      if ((long)uVar15 < 0) {
        operator_delete(local_98);
      }
      if (plVar18 == plVar1) goto LAB_10007fc20;
      bVar3 = *(byte *)((long)plVar18 + 0x4f);
      uVar15 = plVar18[8];
      if (-1 < (char)bVar3) {
        uVar15 = (ulong)bVar3;
      }
      uVar13 = 0;
      if (uVar15 == 0) goto LAB_10007fc24;
      pppppbVar10 = (byte *****)(plVar18 + 7);
      local_98 = (byte ****)0x0;
      pppppbVar16 = (byte *****)*pppppbVar10;
      if (-1 < (char)bVar3) {
        pppppbVar16 = pppppbVar10;
      }
      do {
        if (*(byte *)pppppbVar16 - 0x3a < 0xfffffff6) goto LAB_10007fc20;
        uVar15 = uVar15 - 1;
        pppppbVar16 = (byte *****)((long)pppppbVar16 + 1);
      } while (uVar15 != 0);
      piVar11 = ___error();
      *piVar11 = 0;
      pppppbVar16 = (byte *****)plVar18[7];
      if (-1 < *(char *)((long)plVar18 + 0x4f)) {
        pppppbVar16 = pppppbVar10;
      }
      lVar12 = _strtoll((char *)pppppbVar16,(char **)&local_98,10);
      (&local_80)[lVar19] = lVar12;
      piVar11 = ___error();
      lVar7 = local_80;
      if (*piVar11 == 0x22) goto LAB_10007fc20;
      pppppbVar16 = (byte *****)plVar18[7];
      if (-1 < *(char *)((long)plVar18 + 0x4f)) {
        pppppbVar16 = pppppbVar10;
      }
      if ((((byte *****)local_98 == pppppbVar16) || (*(byte *)local_98 != 0)) ||
         (lVar12 - 0x80000000U < 0xffffffff80000001)) goto LAB_10007fc20;
      lVar19 = lVar19 + 1;
    } while (lVar19 != 3);
    if ((local_80 <= lStack_78) && (iVar8 = FUN_100080b84(param_1), iVar8 != 0)) {
      uVar13 = 1;
      if (local_70 <= (long)(ulong)param_4 && lVar7 <= param_3) {
        uVar13 = 2;
      }
      goto LAB_10007fc24;
    }
  }
  else if (cVar4 == '\x05') {
    if ((int)*param_2 == 0x61636f6c && *(char *)((long)param_2 + 4) == 'l') goto LAB_10007fc60;
  }
  else if (cVar4 == '\b') {
    if (*param_2 != 0x635f63696c627570) goto LAB_10007fbcc;
LAB_10007fc60:
    uVar13 = 0;
    if ((param_3 < 1) || ((int)param_4 < 1)) goto LAB_10007fc24;
    goto LAB_10007fc74;
  }
LAB_10007fc20:
  uVar13 = 0;
LAB_10007fc24:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return uVar13;
}



