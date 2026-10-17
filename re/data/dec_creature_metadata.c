// ==== InitCreature @ 100102424 ====

/* Creature::InitCreature(unsigned int, int) */

ulong __thiscall Creature::InitCreature(Creature *this,uint param_1,int param_2)

{
  undefined *puVar1;
  CTableCache *pCVar2;
  ulong uVar3;
  
  puVar1 = PTR_s_instance_100f7da60;
  pCVar2 = DatabaseMgr::GetTable<CreatureAppearance>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  uVar3 = (**(code **)(*(long *)pCVar2 + 0x18))(pCVar2,param_1,this + 0x6a0);
  if ((uVar3 & 1) == 0) {
    System::Println("no appearance for creature entry %d.");
  }
  else {
    pCVar2 = DatabaseMgr::GetTable<CreaturePrototype>(*(DatabaseMgr **)puVar1);
    (**(code **)(*(long *)pCVar2 + 0x18))(pCVar2,param_1,this + 0x760);
    SetEmoteState(this,param_2);
    *(undefined8 *)(this + 0x750) = *(undefined8 *)(this + 0x748);
  }
  return uVar3;
}



// ==== RefreshViewState @ 100103f18 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Creature::RefreshViewState() */

void __thiscall Creature::RefreshViewState(Creature *this)

{
  char ***pppcVar1;
  undefined *puVar2;
  int iVar3;
  uint uVar4;
  ulong uVar5;
  long lVar6;
  Unit *this_00;
  long *plVar7;
  undefined8 uVar8;
  uint uVar9;
  long lVar10;
  undefined1 auStack_f0 [4];
  float local_ec;
  vector3d avStack_e4 [4];
  float local_e0;
  char **local_d8;
  undefined8 uStack_d0;
  long local_c8;
  char local_c0 [16];
  undefined8 uStack_b0;
  char acStack_a8 [32];
  undefined8 uStack_88;
  char local_80 [32];
  undefined8 local_60;
  char acStack_58 [32];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)(this + 0x6f0) != 0) {
    FontMgr::drawIcon3dEnd(*(FontMgr **)PTR_s_instance_100f7dbb0,*(long *)(this + 0x6f0));
    *(undefined8 *)(this + 0x6f0) = 0;
  }
  uVar5 = (**(code **)(*(long *)this + 0x240))(this);
  puVar2 = PTR_s_instance_100f7dbe0;
  if ((uVar5 & 1) != 0) goto LAB_1001040e0;
  acStack_58[0] = '\0';
  acStack_58[1] = '\0';
  acStack_58[2] = '\0';
  acStack_58[3] = '\0';
  acStack_58[4] = '\0';
  acStack_58[5] = '\0';
  acStack_58[6] = '\0';
  acStack_58[7] = '\0';
  local_60 = 0;
  acStack_58[0x10] = '\0';
  acStack_58[0x11] = '\0';
  acStack_58[0x12] = '\0';
  acStack_58[0x13] = '\0';
  acStack_58[0x14] = '\0';
  acStack_58[0x15] = '\0';
  acStack_58[0x16] = '\0';
  acStack_58[0x17] = '\0';
  acStack_58[8] = '\0';
  acStack_58[9] = '\0';
  acStack_58[10] = '\0';
  acStack_58[0xb] = '\0';
  acStack_58[0xc] = '\0';
  acStack_58[0xd] = '\0';
  acStack_58[0xe] = '\0';
  acStack_58[0xf] = '\0';
  local_80[8] = '\0';
  local_80[9] = '\0';
  local_80[10] = '\0';
  local_80[0xb] = '\0';
  local_80[0xc] = '\0';
  local_80[0xd] = '\0';
  local_80[0xe] = '\0';
  local_80[0xf] = '\0';
  local_80[0] = '\0';
  local_80[1] = '\0';
  local_80[2] = '\0';
  local_80[3] = '\0';
  local_80[4] = '\0';
  local_80[5] = '\0';
  local_80[6] = '\0';
  local_80[7] = '\0';
  local_80[0x18] = '\0';
  local_80[0x19] = '\0';
  local_80[0x1a] = '\0';
  local_80[0x1b] = '\0';
  local_80[0x1c] = '\0';
  local_80[0x1d] = '\0';
  local_80[0x1e] = '\0';
  local_80[0x1f] = '\0';
  local_80[0x10] = '\0';
  local_80[0x11] = '\0';
  local_80[0x12] = '\0';
  local_80[0x13] = '\0';
  local_80[0x14] = '\0';
  local_80[0x15] = '\0';
  local_80[0x16] = '\0';
  local_80[0x17] = '\0';
  acStack_a8[0x10] = '\0';
  acStack_a8[0x11] = '\0';
  acStack_a8[0x12] = '\0';
  acStack_a8[0x13] = '\0';
  acStack_a8[0x14] = '\0';
  acStack_a8[0x15] = '\0';
  acStack_a8[0x16] = '\0';
  acStack_a8[0x17] = '\0';
  acStack_a8[8] = '\0';
  acStack_a8[9] = '\0';
  acStack_a8[10] = '\0';
  acStack_a8[0xb] = '\0';
  acStack_a8[0xc] = '\0';
  acStack_a8[0xd] = '\0';
  acStack_a8[0xe] = '\0';
  acStack_a8[0xf] = '\0';
  uStack_88 = 0;
  acStack_a8[0x18] = '\0';
  acStack_a8[0x19] = '\0';
  acStack_a8[0x1a] = '\0';
  acStack_a8[0x1b] = '\0';
  acStack_a8[0x1c] = '\0';
  acStack_a8[0x1d] = '\0';
  acStack_a8[0x1e] = '\0';
  acStack_a8[0x1f] = '\0';
  local_c0[8] = '\0';
  local_c0[9] = '\0';
  local_c0[10] = '\0';
  local_c0[0xb] = '\0';
  local_c0[0xc] = '\0';
  local_c0[0xd] = '\0';
  local_c0[0xe] = '\0';
  local_c0[0xf] = '\0';
  local_c0[0] = '\0';
  local_c0[1] = '\0';
  local_c0[2] = '\0';
  local_c0[3] = '\0';
  local_c0[4] = '\0';
  local_c0[5] = '\0';
  local_c0[6] = '\0';
  local_c0[7] = '\0';
  acStack_a8[0] = '\0';
  acStack_a8[1] = '\0';
  acStack_a8[2] = '\0';
  acStack_a8[3] = '\0';
  acStack_a8[4] = '\0';
  acStack_a8[5] = '\0';
  acStack_a8[6] = '\0';
  acStack_a8[7] = '\0';
  uStack_b0 = 0;
  if ((*(char *)(*(long *)PTR_s_instance_100f7db88 + 0x124) == '\x01') &&
     (lVar6 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar6 != 0)) {
    this_00 = (Unit *)ObjectMgr::GetHero(*(ObjectMgr **)puVar2);
    iVar3 = Unit::GetRelationShip(this_00,(Unit *)this);
    if ((iVar3 != 2) ||
       (lVar10 = *(long *)(this + 8), lVar6 = ObjectMgr::GetHero(*(ObjectMgr **)puVar2),
       lVar10 != *(long *)(lVar6 + 0x508))) goto LAB_100104010;
    uVar9 = 0;
    local_80[8] = s_ui_icons_head_ui_head_questavail_100c95421[10];
    local_80[9] = s_ui_icons_head_ui_head_questavail_100c95421[0xb];
    local_80[10] = s_ui_icons_head_ui_head_questavail_100c95421[0xc];
    local_80[0xb] = s_ui_icons_head_ui_head_questavail_100c95421[0xd];
    local_80[0xc] = s_ui_icons_head_ui_head_questavail_100c95421[0xe];
    local_80[0xd] = s_ui_icons_head_ui_head_questavail_100c95421[0xf];
    local_80[0xe] = s_ui_icons_head_ui_head_questavail_100c95421[0x10];
    local_80[0xf] = s_ui_icons_head_ui_head_questavail_100c95421[0x11];
    local_80[0] = s_ui_icons_head_ui_head_questavail_100c95421[2];
    local_80[1] = s_ui_icons_head_ui_head_questavail_100c95421[3];
    local_80[2] = s_ui_icons_head_ui_head_questavail_100c95421[4];
    local_80[3] = s_ui_icons_head_ui_head_questavail_100c95421[5];
    local_80[4] = s_ui_icons_head_ui_head_questavail_100c95421[6];
    local_80[5] = s_ui_icons_head_ui_head_questavail_100c95421[7];
    local_80[6] = s_ui_icons_head_ui_head_questavail_100c95421[8];
    local_80[7] = s_ui_icons_head_ui_head_questavail_100c95421[9];
    local_80[0x18] = s_ui_icons_head_ui_head_questavail_100c95421[0x1a];
    local_80[0x19] = s_ui_icons_head_ui_head_questavail_100c95421[0x1b];
    local_80[0x1a] = s_ui_icons_head_ui_head_questavail_100c95421[0x1c];
    local_80[0x1b] = s_ui_icons_head_ui_head_questavail_100c95421[0x1d];
    local_80[0x1c] = s_ui_icons_head_ui_head_questavail_100c95421[0x1e];
    local_80[0x1d] = s_ui_icons_head_ui_head_questavail_100c95421[0x1f];
    local_80[0x1e] = s_ui_icons_head_ui_head_questavail_100c95421[0x20];
    local_80[0x1f] = s_ui_icons_head_ui_head_questavail_100c95421[0x21];
    local_80[0x10] = s_ui_icons_head_ui_head_questavail_100c95421[0x12];
    local_80[0x11] = s_ui_icons_head_ui_head_questavail_100c95421[0x13];
    local_80[0x12] = s_ui_icons_head_ui_head_questavail_100c95421[0x14];
    local_80[0x13] = s_ui_icons_head_ui_head_questavail_100c95421[0x15];
    local_80[0x14] = s_ui_icons_head_ui_head_questavail_100c95421[0x16];
    local_80[0x15] = s_ui_icons_head_ui_head_questavail_100c95421[0x17];
    local_80[0x16] = s_ui_icons_head_ui_head_questavail_100c95421[0x18];
    local_80[0x17] = s_ui_icons_head_ui_head_questavail_100c95421[0x19];
    acStack_58[0] = s_ui_icons_head_ui_head_questunfin_100c9544a[1];
    acStack_58[1] = s_ui_icons_head_ui_head_questunfin_100c9544a[2];
    acStack_58[2] = s_ui_icons_head_ui_head_questunfin_100c9544a[3];
    acStack_58[3] = s_ui_icons_head_ui_head_questunfin_100c9544a[4];
    acStack_58[4] = s_ui_icons_head_ui_head_questunfin_100c9544a[5];
    acStack_58[5] = s_ui_icons_head_ui_head_questunfin_100c9544a[6];
    acStack_58[6] = s_ui_icons_head_ui_head_questunfin_100c9544a[7];
    acStack_58[7] = s_ui_icons_head_ui_head_questunfin_100c9544a[8];
    local_60 = ram0x000100c95443;
    acStack_58[0x10] = s_ui_icons_head_ui_head_questunfin_100c9544a[0x11];
    acStack_58[0x11] = s_ui_icons_head_ui_head_questunfin_100c9544a[0x12];
    acStack_58[0x12] = s_ui_icons_head_ui_head_questunfin_100c9544a[0x13];
    acStack_58[0x13] = s_ui_icons_head_ui_head_questunfin_100c9544a[0x14];
    acStack_58[0x14] = s_ui_icons_head_ui_head_questunfin_100c9544a[0x15];
    acStack_58[0x15] = s_ui_icons_head_ui_head_questunfin_100c9544a[0x16];
    acStack_58[0x16] = s_ui_icons_head_ui_head_questunfin_100c9544a[0x17];
    acStack_58[0x17] = s_ui_icons_head_ui_head_questunfin_100c9544a[0x18];
    acStack_58[8] = s_ui_icons_head_ui_head_questunfin_100c9544a[9];
    acStack_58[9] = s_ui_icons_head_ui_head_questunfin_100c9544a[10];
    acStack_58[10] = s_ui_icons_head_ui_head_questunfin_100c9544a[0xb];
    acStack_58[0xb] = s_ui_icons_head_ui_head_questunfin_100c9544a[0xc];
    acStack_58[0xc] = s_ui_icons_head_ui_head_questunfin_100c9544a[0xd];
    acStack_58[0xd] = s_ui_icons_head_ui_head_questunfin_100c9544a[0xe];
    acStack_58[0xe] = s_ui_icons_head_ui_head_questunfin_100c9544a[0xf];
    acStack_58[0xf] = s_ui_icons_head_ui_head_questunfin_100c9544a[0x10];
    local_c0[8] = s_ui_icons_head_sj2_png_100c953e3[8];
    local_c0[9] = s_ui_icons_head_sj2_png_100c953e3[9];
    local_c0[10] = s_ui_icons_head_sj2_png_100c953e3[10];
    local_c0[0xb] = s_ui_icons_head_sj2_png_100c953e3[0xb];
    local_c0[0xc] = s_ui_icons_head_sj2_png_100c953e3[0xc];
    local_c0[0xd] = s_ui_icons_head_sj2_png_100c953e3[0xd];
    local_c0[0xe] = s_ui_icons_head_sj2_png_100c953e3[0xe];
    local_c0[0xf] = s_ui_icons_head_sj2_png_100c953e3[0xf];
    local_c0[0] = s_ui_icons_head_sj2_png_100c953e3[0];
    local_c0[1] = s_ui_icons_head_sj2_png_100c953e3[1];
    local_c0[2] = s_ui_icons_head_sj2_png_100c953e3[2];
    local_c0[3] = s_ui_icons_head_sj2_png_100c953e3[3];
    local_c0[4] = s_ui_icons_head_sj2_png_100c953e3[4];
    local_c0[5] = s_ui_icons_head_sj2_png_100c953e3[5];
    local_c0[6] = s_ui_icons_head_sj2_png_100c953e3[6];
    local_c0[7] = s_ui_icons_head_sj2_png_100c953e3[7];
    acStack_a8[0] = s_ui_icons_head_ui_head_questlowLe_100c953f9[2];
    acStack_a8[1] = s_ui_icons_head_ui_head_questlowLe_100c953f9[3];
    acStack_a8[2] = s_ui_icons_head_ui_head_questlowLe_100c953f9[4];
    acStack_a8[3] = s_ui_icons_head_ui_head_questlowLe_100c953f9[5];
    acStack_a8[4] = s_ui_icons_head_ui_head_questlowLe_100c953f9[6];
    acStack_a8[5] = s_ui_icons_head_ui_head_questlowLe_100c953f9[7];
    acStack_a8[6] = s_ui_icons_head_ui_head_questlowLe_100c953f9[8];
    acStack_a8[7] = s_ui_icons_head_ui_head_questlowLe_100c953f9[9];
    uStack_b0 = ram0x000100c953f3;
    acStack_a8[0x10] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x12];
    acStack_a8[0x11] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x13];
    acStack_a8[0x12] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x14];
    acStack_a8[0x13] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x15];
    acStack_a8[0x14] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x16];
    acStack_a8[0x15] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x17];
    acStack_a8[0x16] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x18];
    acStack_a8[0x17] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x19];
    acStack_a8[8] = s_ui_icons_head_ui_head_questlowLe_100c953f9[10];
    acStack_a8[9] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0xb];
    acStack_a8[10] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0xc];
    acStack_a8[0xb] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0xd];
    acStack_a8[0xc] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0xe];
    acStack_a8[0xd] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0xf];
    acStack_a8[0xe] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x10];
    acStack_a8[0xf] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x11];
    uStack_88 = ram0x000100c9541b;
    acStack_a8[0x18] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x1a];
    acStack_a8[0x19] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x1b];
    acStack_a8[0x1a] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x1c];
    acStack_a8[0x1b] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x1d];
    acStack_a8[0x1c] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x1e];
    acStack_a8[0x1d] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x1f];
    acStack_a8[0x1e] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x20];
    acStack_a8[0x1f] = s_ui_icons_head_ui_head_questlowLe_100c953f9[0x21];
  }
  else {
LAB_100104010:
    uVar9 = 1;
  }
  lVar6 = ObjectMgr::GetHero(*(ObjectMgr **)puVar2);
  if (lVar6 != 0) {
    plVar7 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)puVar2);
    uVar4 = (**(code **)(*plVar7 + 0x148))(plVar7,this);
    if ((uVar4 & uVar9) != 0) goto LAB_1001040e0;
  }
  GetHeadIconName(this,local_c0);
  if (local_c0[0] != '\0') {
    local_d8 = (char **)0x0;
    uStack_d0 = 0;
    local_c8 = 0;
    IconMgr::AutoMakeFileName(local_c0,&local_d8,0);
    (**(code **)(*(long *)this + 0x78))(avStack_e4,this);
    (**(code **)(*(long *)this + 0x1e8))(auStack_f0,this);
    local_e0 = local_ec + local_e0;
    pppcVar1 = (char ***)local_d8;
    if (-1 < local_c8) {
      pppcVar1 = &local_d8;
    }
    uVar8 = FontMgr::drawIcon3dBegin
                      (*(FontMgr **)PTR_s_instance_100f7dbb0,(char *)pppcVar1,avStack_e4);
    *(undefined8 *)(this + 0x6f0) = uVar8;
    if (local_c8 < 0) {
      GlitchFree(local_d8);
    }
  }
LAB_1001040e0:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== GetScaleRate @ 1001051cc ====

/* Creature::GetScaleRate() */

undefined4 __thiscall Creature::GetScaleRate(Creature *this)

{
  int iVar1;
  CTableCache *pCVar2;
  CreatureDisplayInfo aCStack_70 [12];
  undefined4 local_64;
  void *local_58;
  char local_41;
  void *local_40;
  char local_29;
  
  pCVar2 = DatabaseMgr::GetTable<CreatureDisplayInfo>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  CreatureDisplayInfo::CreatureDisplayInfo(aCStack_70);
  iVar1 = (**(code **)(*(long *)pCVar2 + 0x18))(pCVar2,*(undefined4 *)(this + 0x6d8),aCStack_70);
  if (local_29 < '\0') {
    operator_delete(local_40);
  }
  if (local_41 < '\0') {
    operator_delete(local_58);
  }
  if (iVar1 == 0) {
    local_64 = 0;
  }
  return local_64;
}



