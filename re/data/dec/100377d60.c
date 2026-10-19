// ==== displayCallback @ 100377d60 ====

/* CPageAuction::displayCallback(int, int, long) */

void __thiscall
CPageAuction::displayCallback(CPageAuction *this,int param_1,int param_2,long param_3)

{
  float *pfVar1;
  char *****pppppcVar2;
  float fVar3;
  undefined *puVar4;
  float fVar5;
  float fVar6;
  int iVar7;
  long lVar8;
  IVideoDriver *pIVar9;
  ulong uVar10;
  long *plVar11;
  code *UNRECOVERED_JUMPTABLE;
  long *plVar12;
  undefined1 auVar13 [16];
  undefined8 uVar14;
  undefined8 uVar15;
  long *local_128;
  undefined8 local_120;
  undefined8 uStack_118;
  char ****local_108;
  undefined8 uStack_100;
  long local_f8;
  int local_f0;
  int iStack_ec;
  int iStack_e8;
  int iStack_e4;
  char acStack_d8 [128];
  long local_58;
  
  fVar5 = _scaling_X;
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((ulong)param_3 < 0x34) {
    if (param_3 != 0x33) {
      uVar10 = ScrollCycle::IsIdelState(*(ScrollCycle **)(this + 0x228));
      plVar11 = *(long **)(this + ((ulong)((uint)((int)param_3 * 0xf1) >> 0xc) & 0xf) * 8 + 0x3c8);
      if ((uVar10 & 1) == 0) {
        UNRECOVERED_JUMPTABLE = *(code **)(*plVar11 + 0x70);
        lVar8 = *(long *)PTR____stack_chk_guard_100f7c500;
        plVar12 = plVar11;
      }
      else {
        plVar12 = *(long **)(this + 0x3c0);
        if (plVar11 != plVar12) goto LAB_100377d94;
        UNRECOVERED_JUMPTABLE = *(code **)(*plVar12 + 0x70);
        lVar8 = *(long *)PTR____stack_chk_guard_100f7c500;
      }
      if (lVar8 == local_58) {
                    /* WARNING: Could not recover jumptable at 0x000100378018. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*UNRECOVERED_JUMPTABLE)(plVar12,param_1,param_2,param_3);
        return;
      }
      goto LAB_10037801c;
    }
    if (*(int *)(this + 0x588) != 0) {
      uVar14 = *(undefined8 *)(this + 0x480);
      uVar15 = *(undefined8 *)(this + 0x478);
      iVar7 = _IsDevice_iPad();
      fVar6 = _scaling_X;
      fVar3 = _scaling_X;
      if (iVar7 == 0) {
        fVar3 = _scaling_Y;
      }
      auVar13._4_4_ = param_2;
      auVar13._0_4_ = param_1;
      auVar13._8_4_ = ((int)uVar14 + param_1) - (int)uVar15;
      auVar13._12_4_ = ((int)((ulong)uVar14 >> 0x20) + param_2) - (int)((ulong)uVar15 >> 0x20);
      auVar13 = NEON_scvtf(auVar13,4);
      iVar7 = _IsDevice_iPad();
      pfVar1 = &_scaling_X;
      if (iVar7 == 0) {
        pfVar1 = &_scaling_Y;
      }
      local_f0 = (int)(fVar5 * auVar13._0_4_);
      iStack_ec = (int)(fVar3 * auVar13._4_4_);
      iStack_e8 = (int)(fVar6 * auVar13._8_4_);
      iStack_e4 = (int)(*pfVar1 * auVar13._12_4_);
      Item::GetIconName((Item *)(this + 0x488),acStack_d8);
      local_108 = (char ****)0x0;
      uStack_100 = 0;
      local_f8 = 0;
      IconMgr::AutoMakeFileName(acStack_d8,&local_108,0);
      puVar4 = PTR_s_instance_100f7dbb8;
      pppppcVar2 = (char *****)local_108;
      if (-1 < local_f8) {
        pppppcVar2 = &local_108;
      }
      lVar8 = IconMgr::AddIcon(*(IconMgr **)PTR_s_instance_100f7dbb8,(char *)pppppcVar2,false);
      local_120 = *(undefined8 *)(lVar8 + 0x1c);
      uStack_118 = *(undefined8 *)(lVar8 + 0x24);
      pIVar9 = *(IVideoDriver **)(_s_irrDevice + 0x20);
      local_128 = *(long **)(*(long *)puVar4 + 0x28);
      if (local_128 != (long *)0x0) {
        *(int *)(local_128 + 1) = (int)local_128[1] + 1;
      }
      glitch::video::C2DDriver::draw2DImage
                (pIVar9,(intrusive_ptr *)&local_128,(rect *)&local_f0,(rect *)&local_120,(rect *)0x0
                 ,(SColor *)0x0,false);
      plVar11 = local_128;
      if ((local_128 != (long *)0x0) &&
         (iVar7 = (int)local_128[1] + -1, *(int *)(local_128 + 1) = iVar7, iVar7 == 0)) {
        (**(code **)(*local_128 + 0x10))(local_128);
        (**(code **)(*plVar11 + 8))(plVar11);
      }
      IconMgr::RemoveIcon(*(IconMgr **)puVar4,lVar8);
      if (local_f8 < 0) {
        GlitchFree(local_108);
      }
    }
  }
LAB_100377d94:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
LAB_10037801c:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
