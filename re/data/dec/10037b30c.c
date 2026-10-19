// ==== displayCallback @ 10037b30c ====

/* CPageAuctionList::displayCallback(int, int, long) */

void __thiscall
CPageAuctionList::displayCallback(CPageAuctionList *this,int param_1,int param_2,long param_3)

{
  float *pfVar1;
  char ***pppcVar2;
  uint uVar3;
  undefined *puVar4;
  int iVar5;
  long lVar6;
  long *plVar7;
  IVideoDriver *pIVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  long *local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  char **local_138;
  undefined8 uStack_130;
  long local_128;
  int local_120;
  int iStack_11c;
  int local_118;
  int iStack_114;
  int local_110;
  int local_10c;
  int iStack_108;
  int local_104;
  char acStack_100 [128];
  long local_80;
  
  local_80 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar6 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if ((0xfffffffffffffff7 < param_3 - 0x43U) && (lVar6 != 0)) {
    uVar3 = *(uint *)(*(long *)(*(long *)(this + 0x630) + (ulong)((int)param_3 - 0x3b) * 8) + 8);
    if ((uVar3 < 0x19) && ((int)uVar3 < *(int *)(lVar6 + 0x7eb4))) {
      fVar12 = *(float *)(this + 0x64c);
      fVar14 = *(float *)(this + 0x648);
      fVar13 = *(float *)(this + 0x654);
      fVar16 = *(float *)(this + 0x650);
      iVar11 = (int)(_scaling_X * (float)param_1);
      local_110 = iVar11;
      iVar5 = _IsDevice_iPad();
      fVar15 = _scaling_X;
      if (iVar5 == 0) {
        fVar15 = _scaling_Y;
      }
      iVar10 = (int)(fVar15 * (float)param_2);
      iVar9 = (int)(_scaling_X * (float)(param_1 + (int)((fVar12 - fVar14) / 20.0 + 0.5)));
      local_10c = iVar10;
      iStack_108 = iVar9;
      iVar5 = _IsDevice_iPad();
      pfVar1 = &_scaling_X;
      if (iVar5 == 0) {
        pfVar1 = &_scaling_Y;
      }
      iStack_114 = (int)(*pfVar1 * (float)(param_2 + (int)((fVar13 - fVar16) / 20.0 + 0.5)));
      plVar7 = *(long **)(this + 0x360);
      local_120 = iVar11;
      iStack_11c = iVar10;
      local_118 = iVar9;
      local_104 = iStack_114;
      if (plVar7 != (long *)0x0) {
        (**(code **)(*plVar7 + 0x98))(plVar7,&local_120);
      }
      Item::GetIconName((Item *)(lVar6 + (ulong)uVar3 * 0x100 + 0x1240),acStack_100);
      local_138 = (char **)0x0;
      uStack_130 = 0;
      local_128 = 0;
      IconMgr::AutoMakeFileName(acStack_100,&local_138,0);
      puVar4 = PTR_s_instance_100f7dbb8;
      pppcVar2 = (char ***)local_138;
      if (-1 < local_128) {
        pppcVar2 = &local_138;
      }
      lVar6 = IconMgr::AddIcon(*(IconMgr **)PTR_s_instance_100f7dbb8,(char *)pppcVar2,false);
      uStack_148 = *(undefined8 *)(lVar6 + 0x24);
      local_150 = *(undefined8 *)(lVar6 + 0x1c);
      pIVar8 = *(IVideoDriver **)(_s_irrDevice + 0x20);
      local_158 = *(long **)(*(long *)puVar4 + 0x28);
      if (local_158 != (long *)0x0) {
        *(int *)(local_158 + 1) = (int)local_158[1] + 1;
      }
      glitch::video::C2DDriver::draw2DImage
                (pIVar8,(intrusive_ptr *)&local_158,(rect *)&local_110,(rect *)&local_150,
                 (rect *)&local_120,(SColor *)0x0,false);
      plVar7 = local_158;
      if ((local_158 != (long *)0x0) &&
         (iVar5 = (int)local_158[1] + -1, *(int *)(local_158 + 1) = iVar5, iVar5 == 0)) {
        (**(code **)(*local_158 + 0x10))(local_158);
        (**(code **)(*plVar7 + 8))(plVar7);
      }
      IconMgr::RemoveIcon(*(IconMgr **)puVar4,lVar6);
      if (local_128 < 0) {
        GlitchFree(local_138);
      }
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_80) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
