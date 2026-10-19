// ==== displayCallback @ 10026e8dc ====

/* DlgMailBox::displayCallback(int, int, long) */

void __thiscall DlgMailBox::displayCallback(DlgMailBox *this,int param_1,int param_2,long param_3)

{
  char *******pppppppcVar1;
  float *pfVar2;
  undefined *puVar3;
  long *plVar4;
  bool bVar5;
  int iVar6;
  IVideoDriver *pIVar7;
  long lVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  float fVar13;
  long *local_158;
  int local_150;
  int local_14c;
  int local_148;
  int local_144;
  undefined8 local_140;
  undefined8 uStack_138;
  char ******local_128;
  undefined8 uStack_120;
  long local_118;
  int local_110;
  int local_10c;
  int iStack_108;
  int local_104;
  char acStack_100 [128];
  long local_80;
  
  local_80 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((-1 < param_3) &&
     ((param_3 == 8 ||
      (param_3 < (*(long *)(this + 0x270) - *(long *)(this + 0x268)) * 0x8000000 >> 0x20)))) {
    lVar8 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 400);
    iVar10 = (int)(_scaling_X * (float)param_1);
    local_110 = iVar10;
    iVar6 = _IsDevice_iPad();
    fVar13 = _scaling_X;
    if (iVar6 == 0) {
      fVar13 = _scaling_Y;
    }
    iVar9 = (int)(fVar13 * (float)param_2);
    iVar12 = (int)(_scaling_X * (float)(param_1 + 0x16));
    local_10c = iVar9;
    iStack_108 = iVar12;
    iVar6 = _IsDevice_iPad();
    pfVar2 = &_scaling_X;
    if (iVar6 == 0) {
      pfVar2 = &_scaling_Y;
    }
    iVar11 = (int)(*pfVar2 * (float)(param_2 + 0x16));
    local_104 = iVar11;
    iVar6 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(this + 0x228),(int)param_3);
    if ((param_3 == 8) || (-1 < iVar6)) {
      if (param_3 == 8) {
        bVar5 = false;
      }
      else {
        bVar5 = *(int *)(lVar8 + (long)iVar6 * 0x40 + 0x40) == 1;
      }
      _sprintf(acStack_100,"ui/icons/mail/%s");
      local_128 = (char ******)0x0;
      uStack_120 = 0;
      local_118 = 0;
      IconMgr::AutoMakeFileName(acStack_100,&local_128,0);
      pppppppcVar1 = (char *******)local_128;
      if (-1 < local_118) {
        pppppppcVar1 = &local_128;
      }
      lVar8 = IconMgr::AddIcon(*(IconMgr **)PTR_s_instance_100f7dbb8,(char *)pppppppcVar1,bVar5);
      uStack_138 = *(undefined8 *)(lVar8 + 0x24);
      local_140 = *(undefined8 *)(lVar8 + 0x1c);
      local_150 = iVar10;
      local_14c = iVar9;
      local_148 = iVar12;
      local_144 = iVar11;
      if (param_3 != 8) {
        fVar13 = *(float *)(this + 0x344);
        iVar6 = _IsDevice_iPad();
        pfVar2 = &_scaling_X;
        if (iVar6 == 0) {
          pfVar2 = &_scaling_Y;
        }
        if ((int)(fVar13 * *pfVar2) < iVar11) {
          fVar13 = *(float *)(this + 0x344);
          iVar6 = _IsDevice_iPad();
          pfVar2 = &_scaling_X;
          if (iVar6 == 0) {
            pfVar2 = &_scaling_Y;
          }
          local_144 = (int)(fVar13 * *pfVar2);
        }
        fVar13 = *(float *)(this + 0x340);
        iVar6 = _IsDevice_iPad();
        pfVar2 = &_scaling_X;
        if (iVar6 == 0) {
          pfVar2 = &_scaling_Y;
        }
        if (iVar9 < (int)(fVar13 * *pfVar2)) {
          fVar13 = *(float *)(this + 0x340);
          iVar6 = _IsDevice_iPad();
          pfVar2 = &_scaling_X;
          if (iVar6 == 0) {
            pfVar2 = &_scaling_Y;
          }
          local_14c = (int)(fVar13 * *pfVar2);
        }
      }
      puVar3 = PTR_s_instance_100f7dbb8;
      pIVar7 = *(IVideoDriver **)(_s_irrDevice + 0x20);
      local_158 = *(long **)(*(long *)PTR_s_instance_100f7dbb8 + 0x28);
      if (local_158 != (long *)0x0) {
        *(int *)(local_158 + 1) = (int)local_158[1] + 1;
      }
      glitch::video::C2DDriver::draw2DImage
                (pIVar7,(intrusive_ptr *)&local_158,(rect *)&local_110,(rect *)&local_140,
                 (rect *)&local_150,(SColor *)0x0,true);
      plVar4 = local_158;
      if ((local_158 != (long *)0x0) &&
         (iVar6 = (int)local_158[1] + -1, *(int *)(local_158 + 1) = iVar6, iVar6 == 0)) {
        (**(code **)(*local_158 + 0x10))(local_158);
        (**(code **)(*plVar4 + 8))(plVar4);
      }
      IconMgr::RemoveIcon(*(IconMgr **)puVar3,lVar8);
      if (local_118 < 0) {
        GlitchFree(local_128);
      }
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_80) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
