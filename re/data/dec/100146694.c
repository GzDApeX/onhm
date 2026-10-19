// ==== RefreshViewState @ 100146694 ====

/* StaticObject::RefreshViewState() */

void __thiscall StaticObject::RefreshViewState(StaticObject *this)

{
  char *pcVar1;
  char ***pppcVar2;
  float fVar3;
  ulong uVar4;
  long lVar5;
  undefined8 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  undefined4 local_d8;
  float fStack_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  float local_c8;
  undefined4 local_c4;
  char **local_c0;
  undefined8 uStack_b8;
  long local_b0;
  char local_a8 [128];
  long local_28;
  
  local_28 = *(long *)PTR____stack_chk_guard_100f7c500;
  RefreshViewFlashing(this);
  if (*(long *)(this + 0x660) != 0) {
    FontMgr::drawIcon3dEnd(*(FontMgr **)PTR_s_instance_100f7dbb0,*(long *)(this + 0x660));
    *(undefined8 *)(this + 0x660) = 0;
  }
  uVar4 = (**(code **)(*(long *)this + 0x240))(this);
  if ((uVar4 & 1) == 0) {
    local_a8[0x78] = '\0';
    local_a8[0x79] = '\0';
    local_a8[0x7a] = '\0';
    local_a8[0x7b] = '\0';
    local_a8[0x7c] = '\0';
    local_a8[0x7d] = '\0';
    local_a8[0x7e] = '\0';
    local_a8[0x7f] = '\0';
    local_a8[0x71] = '\0';
    local_a8[0x72] = '\0';
    local_a8[0x73] = '\0';
    local_a8[0x74] = '\0';
    local_a8[0x75] = '\0';
    local_a8[0x76] = '\0';
    local_a8[0x77] = '\0';
    local_a8[0x69] = '\0';
    local_a8[0x6a] = '\0';
    local_a8[0x6b] = '\0';
    local_a8[0x6c] = '\0';
    local_a8[0x6d] = '\0';
    local_a8[0x6e] = '\0';
    local_a8[0x6f] = '\0';
    local_a8[0x70] = 0;
    local_a8[0x61] = '\0';
    local_a8[0x62] = '\0';
    local_a8[99] = '\0';
    local_a8[100] = '\0';
    local_a8[0x65] = '\0';
    local_a8[0x66] = '\0';
    local_a8[0x67] = '\0';
    local_a8[0x68] = '\0';
    local_a8[0x59] = '\0';
    local_a8[0x5a] = '\0';
    local_a8[0x5b] = '\0';
    local_a8[0x5c] = '\0';
    local_a8[0x5d] = '\0';
    local_a8[0x5e] = '\0';
    local_a8[0x5f] = '\0';
    local_a8[0x60] = '\0';
    local_a8[0x51] = '\0';
    local_a8[0x52] = '\0';
    local_a8[0x53] = '\0';
    local_a8[0x54] = '\0';
    local_a8[0x55] = '\0';
    local_a8[0x56] = '\0';
    local_a8[0x57] = '\0';
    local_a8[0x58] = '\0';
    local_a8[0x49] = '\0';
    local_a8[0x4a] = '\0';
    local_a8[0x4b] = '\0';
    local_a8[0x4c] = '\0';
    local_a8[0x4d] = '\0';
    local_a8[0x4e] = '\0';
    local_a8[0x4f] = '\0';
    local_a8[0x50] = '\0';
    local_a8[0x41] = '\0';
    local_a8[0x42] = '\0';
    local_a8[0x43] = '\0';
    local_a8[0x44] = '\0';
    local_a8[0x45] = '\0';
    local_a8[0x46] = '\0';
    local_a8[0x47] = '\0';
    local_a8[0x48] = '\0';
    local_a8[0x39] = '\0';
    local_a8[0x3a] = '\0';
    local_a8[0x3b] = '\0';
    local_a8[0x3c] = '\0';
    local_a8[0x3d] = '\0';
    local_a8[0x3e] = '\0';
    local_a8[0x3f] = '\0';
    local_a8[0x40] = '\0';
    local_a8[0x31] = '\0';
    local_a8[0x32] = '\0';
    local_a8[0x33] = '\0';
    local_a8[0x34] = '\0';
    local_a8[0x35] = '\0';
    local_a8[0x36] = '\0';
    local_a8[0x37] = '\0';
    local_a8[0x38] = '\0';
    local_a8[0x29] = '\0';
    local_a8[0x2a] = '\0';
    local_a8[0x2b] = '\0';
    local_a8[0x2c] = '\0';
    local_a8[0x2d] = '\0';
    local_a8[0x2e] = '\0';
    local_a8[0x2f] = '\0';
    local_a8[0x30] = '\0';
    local_a8[0x21] = '\0';
    local_a8[0x22] = '\0';
    local_a8[0x23] = '\0';
    local_a8[0x24] = '\0';
    local_a8[0x25] = '\0';
    local_a8[0x26] = '\0';
    local_a8[0x27] = '\0';
    local_a8[0x28] = '\0';
    local_a8[0x19] = '\0';
    local_a8[0x1a] = '\0';
    local_a8[0x1b] = '\0';
    local_a8[0x1c] = '\0';
    local_a8[0x1d] = '\0';
    local_a8[0x1e] = '\0';
    local_a8[0x1f] = '\0';
    local_a8[0x20] = '\0';
    local_a8[0x11] = '\0';
    local_a8[0x12] = '\0';
    local_a8[0x13] = '\0';
    local_a8[0x14] = '\0';
    local_a8[0x15] = '\0';
    local_a8[0x16] = '\0';
    local_a8[0x17] = '\0';
    local_a8[0x18] = '\0';
    local_a8[9] = '\0';
    local_a8[10] = '\0';
    local_a8[0xb] = '\0';
    local_a8[0xc] = '\0';
    local_a8[0xd] = '\0';
    local_a8[0xe] = '\0';
    local_a8[0xf] = '\0';
    local_a8[0x10] = '\0';
    local_a8[1] = '\0';
    local_a8[2] = '\0';
    local_a8[3] = '\0';
    local_a8[4] = '\0';
    local_a8[5] = '\0';
    local_a8[6] = '\0';
    local_a8[7] = '\0';
    local_a8[8] = '\0';
    GetHeadIconName(this,local_a8);
    if (local_a8[0] != '\0') {
      local_c0 = (char **)0x0;
      uStack_b8 = 0;
      local_b0 = 0;
      IconMgr::AutoMakeFileName(local_a8,&local_c0,0);
      if (*(long *)(this + 0x80) == 0) {
        (**(code **)(*(long *)this + 0x78))(&local_d8,this);
        local_cc = local_d8;
        local_c4 = local_d0;
        fStack_d4 = fStack_d4 + 1.0;
        uVar7 = SUB41(fStack_d4,0);
        uVar8 = (undefined1)((uint)fStack_d4 >> 8);
        uVar9 = (undefined1)((uint)fStack_d4 >> 0x10);
        uVar10 = (undefined1)((uint)fStack_d4 >> 0x18);
      }
      else {
        pcVar1 = s_iconNodeName;
        if (-1 < DAT_100fd5f6f) {
          pcVar1 = (char *)&s_iconNodeName;
        }
        lVar5 = glitch::scene::ISceneNode::getSceneNodeFromUID
                          (*(ISceneNode **)(*(long *)(this + 0x80) + 0x80),pcVar1);
        if (lVar5 == 0) {
          (**(code **)(*(long *)this + 0x78))(&local_d8,this);
          local_cc = local_d8;
          local_c4 = local_d0;
          lVar5 = Model::GetBoundingBox(*(Model **)(this + 0x80));
          fVar3 = *(float *)(lVar5 + 0x10) + 0.4;
          uVar7 = SUB41(fVar3,0);
          uVar8 = (undefined1)((uint)fVar3 >> 8);
          uVar9 = (undefined1)((uint)fVar3 >> 0x10);
          uVar10 = (undefined1)((uint)fVar3 >> 0x18);
        }
        else {
          glitch::scene::ISceneNode::getAbsolutePosition();
          uVar7 = SUB41(fStack_d4,0);
          uVar8 = (undefined1)((uint)fStack_d4 >> 8);
          uVar9 = (undefined1)((uint)fStack_d4 >> 0x10);
          uVar10 = (undefined1)((uint)fStack_d4 >> 0x18);
          local_cc = local_d8;
          local_c4 = local_d0;
        }
      }
      local_c8 = (float)CONCAT13(uVar10,CONCAT12(uVar9,CONCAT11(uVar8,uVar7))) +
                 (float)*(int *)(this + 0x670) / -300.0;
      pppcVar2 = (char ***)local_c0;
      if (-1 < local_b0) {
        pppcVar2 = &local_c0;
      }
      uVar6 = FontMgr::drawIcon3dBegin
                        (*(FontMgr **)PTR_s_instance_100f7dbb0,(char *)pppcVar2,
                         (vector3d *)&local_cc);
      *(undefined8 *)(this + 0x660) = uVar6;
      if (local_b0 < 0) {
        GlitchFree(local_c0);
      }
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_28) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
