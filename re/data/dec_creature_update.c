// ==== Unit @ 100149174 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Unit::Unit(int) */

Unit * __thiscall Unit::Unit(Unit *this,int param_1)

{
  char *pcVar1;
  undefined8 uVar2;
  undefined4 uVar3;
  undefined8 *puVar4;
  StateManager *this_00;
  AnimationManager *this_01;
  BuffDataList *this_02;
  MoveBase *this_03;
  
  puVar4 = (undefined8 *)LocatableObject::LocatableObject((LocatableObject *)this,param_1);
  *puVar4 = &PTR__Unit_100e794f8;
  puVar4[4] = &PTR__Unit_100e79850;
  *(undefined1 *)((long)puVar4 + 0x20e) = 0;
  puVar4[0x43] = 0;
  puVar4[0x42] = 0;
  puVar4[0x45] = 0;
  puVar4[0x44] = 0;
  puVar4[0x47] = 0;
  puVar4[0x46] = 0;
  puVar4[0x49] = 0;
  puVar4[0x48] = 0;
  puVar4[0x4b] = 0;
  puVar4[0x4a] = 0;
  puVar4[0x4d] = 0;
  puVar4[0x4c] = 0;
  *(undefined1 *)(puVar4 + 0x4e) = 0;
  puVar4[0x50] = 0;
  puVar4[0x4f] = 0;
  puVar4[0x52] = 0;
  puVar4[0x51] = 0;
  puVar4[0x54] = 0;
  puVar4[0x53] = 0;
  puVar4[0x56] = 0;
  puVar4[0x55] = 0;
  puVar4[0x58] = 0;
  puVar4[0x57] = 0;
  puVar4[0x5a] = 0;
  puVar4[0x59] = 0;
  puVar4[0x5b] = DAT_100d09398;
  *(undefined4 *)(puVar4 + 0x5c) = 0x96;
  *(undefined8 *)((long)puVar4 + 0x30c) = 0;
  *(undefined8 *)((long)puVar4 + 0x304) = 0;
  *(undefined4 *)(puVar4 + 99) = 0;
  *(undefined1 *)((long)puVar4 + 0x31c) = 0;
  *(undefined8 *)((long)puVar4 + 0x2f4) = 0;
  *(undefined8 *)((long)puVar4 + 0x2f9) = 0;
  *(undefined8 *)((long)puVar4 + 0x2ec) = 0;
  *(undefined8 *)((long)puVar4 + 0x2e4) = 0;
  uVar2 = _DAT_100d10eb0;
  puVar4[0x65] = _UNK_100d10eb8;
  puVar4[100] = uVar2;
  pcVar1 = (char *)(puVar4 + 0x6b);
  puVar4[0x6c] = 0;
  pcVar1[0] = '\0';
  pcVar1[1] = '\0';
  pcVar1[2] = '\0';
  pcVar1[3] = '\0';
  pcVar1[4] = '\0';
  pcVar1[5] = '\0';
  pcVar1[6] = '\0';
  pcVar1[7] = '\0';
  puVar4[0x6e] = 0;
  puVar4[0x6d] = 0;
  puVar4[0x70] = 0;
  puVar4[0x6f] = 0;
  puVar4[0x72] = 0;
  puVar4[0x71] = 0;
  puVar4[0x74] = 0;
  puVar4[0x73] = 0;
  puVar4[0x76] = 0;
  puVar4[0x75] = 0;
  *(undefined1 *)((long)puVar4 + 0x3bc) = 1;
  *(undefined1 *)((long)puVar4 + 0x3be) = 0;
  *(undefined4 *)(puVar4 + 0x78) = 0;
  puVar4[0x7a] = 0;
  puVar4[0x79] = 0;
  puVar4[0x7c] = 0;
  puVar4[0x7b] = 0;
  FUN_10015236c(puVar4 + 0x7d);
  FUN_10015236c(this + 0x440);
  this[0x4a8] = (Unit)0x0;
  *(undefined8 *)(this + 0x4b4) = 0;
  *(undefined8 *)(this + 0x4ac) = 0;
  *(undefined8 *)(this + 0x4bc) = 0x100000000;
  *(undefined8 *)(this + 0x4c8) = 0;
  *(undefined4 *)(this + 0x4d0) = 0xff;
  *(undefined8 *)(this + 0x518) = 0;
  *(undefined8 *)(this + 0x528) = 0;
  *(undefined8 *)(this + 0x520) = 0;
  *(undefined8 *)(this + 0x540) = 0;
  *(undefined8 *)(this + 0x538) = 0;
  *(undefined8 *)(this + 0x4d8) = 0;
  *(undefined8 *)(this + 0x4e8) = 0;
  *(undefined8 *)(this + 0x4e0) = 0;
  *(undefined2 *)(this + 0x4f0) = 0;
  *(undefined8 *)(this + 0x4fc) = 0;
  *(undefined8 *)(this + 0x4f4) = 0;
  *(undefined8 *)(this + 0x50c) = 0;
  *(undefined8 *)(this + 0x504) = 0;
  *(Unit **)(this + 0x530) = this + 0x538;
  this[0x548] = (Unit)0x0;
  *(undefined4 *)(this + 0x564) = 0;
  *(undefined8 *)(this + 0x559) = 0;
  *(undefined8 *)(this + 0x554) = 0;
  *(undefined8 *)(this + 0x54c) = 0;
  *(undefined8 *)(this + 0x568) = DAT_100d10e80;
  this[0x570] = (Unit)0x1;
  *(undefined4 *)(this + 0x574) = 0;
  *(undefined8 *)(this + 0x580) = 0;
  *(undefined4 *)(this + 0x588) = 0;
  *(undefined8 *)(this + 0x590) = 0;
  this[0x59c] = (Unit)0x0;
  *(undefined4 *)(this + 0x5b0) = 0;
  *(undefined8 *)(this + 0x5a8) = 0;
  *(undefined8 *)(this + 0x5a0) = 0;
  *(undefined8 *)(this + 0x5cc) = 0;
  *(undefined8 *)(this + 0x5c4) = 0;
  *(undefined8 *)(this + 0x5bc) = 0;
  *(undefined8 *)(this + 0x5dc) = 0xffffffff;
  *(undefined4 *)(this + 0x5e4) = 0x3f99999a;
  *(undefined8 *)(this + 0x5e8) = 0;
  *(undefined2 *)(this + 0x5f0) = 0;
  *(undefined8 *)(this + 0x578) = 0xffffffff00000000;
  *(undefined4 *)(this + 0x604) = 0;
  *(undefined8 *)(this + 0x5fc) = 0;
  *(undefined8 *)(this + 0x5f4) = 0;
  *(undefined8 *)(this + 0x61c) = 0;
  *(undefined8 *)(this + 0x614) = 0;
  *(undefined8 *)(this + 0x60c) = 0;
  std::string::reserve((ulong)(puVar4 + 0x42));
  std::string::reserve((ulong)(puVar4 + 0x45));
  std::string::reserve((ulong)(puVar4 + 0x48));
  std::string::reserve((ulong)(puVar4 + 0x4b));
  std::string::reserve((ulong)(puVar4 + 0x4f));
  std::string::reserve((ulong)(puVar4 + 0x55));
  std::string::reserve((ulong)(puVar4 + 0x52));
  std::string::reserve((ulong)(puVar4 + 0x58));
  std::string::reserve((ulong)(puVar4 + 0x5d));
  std::string::assign((char *)(puVar4 + 0x55));
  if ((char)this[0x3df] < '\0') {
    **(undefined1 **)(this + 0x3c8) = 0;
    *(undefined8 *)(this + 0x3d0) = 0;
  }
  else {
    this[0x3c8] = (Unit)0x0;
    this[0x3df] = (Unit)0x0;
  }
  uVar3 = System::Rand(10000,25000);
  *(undefined4 *)(this + 0x598) = uVar3;
  *(undefined4 *)(this + 0x334) = 0;
  *(undefined4 *)(this + 0x348) = 0;
  std::string::assign(pcVar1);
  *(undefined4 *)(this + 0x34c) = 0;
  std::string::assign((char *)(this + 0x370));
  *(undefined4 *)(this + 0x350) = 0;
  std::string::assign((char *)(this + 0x388));
  *(undefined4 *)(this + 0x354) = 0;
  std::string::assign((char *)(this + 0x3a0));
  this_00 = operator_new(0x318);
  StateManager::StateManager(this_00,this);
  *(StateManager **)(this + 0x498) = this_00;
  this_01 = operator_new(0x60);
  AnimationManager::AnimationManager(this_01,this);
  *(AnimationManager **)(this + 0x4a0) = this_01;
  this_02 = operator_new(0x48);
  BuffDataList::BuffDataList(this_02);
  *(BuffDataList **)(this + 0x5e8) = this_02;
  BuffDataList::Init(this_02);
  this[0x3bd] = (Unit)0x1;
  this_03 = operator_new(0x1b8);
  MoveBase::MoveBase(this_03,this);
  *(MoveBase **)(this + 0x600) = this_03;
  *(undefined8 *)(this + 0x448) = 0;
  *(undefined8 *)(this + 0x440) = 0;
  *(undefined8 *)(this + 0x458) = 0;
  *(undefined8 *)(this + 0x450) = 0;
  *(undefined8 *)(this + 0x468) = 0;
  *(undefined8 *)(this + 0x460) = 0;
  *(undefined8 *)(this + 0x478) = 0;
  *(undefined8 *)(this + 0x470) = 0;
  if ((char)this[0x497] < '\0') {
    **(undefined1 **)(this + 0x480) = 0;
    *(undefined8 *)(this + 0x488) = 0;
  }
  else {
    this[0x480] = (Unit)0x0;
    this[0x497] = (Unit)0x0;
  }
  *(undefined4 *)(this + 0x608) = 0xffffffff;
  *(undefined8 *)(this + 0x628) = 0;
  return this;
}



// ==== Update @ 100149d44 ====

/* Unit::Update(int) */

void __thiscall Unit::Update(Unit *this,int param_1)

{
  undefined *puVar1;
  int iVar2;
  uint uVar3;
  ulong uVar4;
  Unit *pUVar5;
  float fVar6;
  float fVar7;
  char *local_50 [2];
  
  *(int *)(this + 0x204) = param_1;
  (**(code **)(*(long *)this + 0x308))();
  puVar1 = PTR_s_instance_100f7dbd0;
  local_50[0] = "3.3.3.2.1.21.unit_subupdate";
  CProfile::profileBegin
            (*(CProfile **)PTR_s_instance_100f7dbd0,"Update","3.3.3.2.1.21.unit_subupdate");
  (**(code **)(*(long *)this + 0xd8))(this,param_1);
  CProfile::profileEnd(*(CProfile **)puVar1,"3.3.3.2.1.21.unit_subupdate");
  uVar4 = (**(code **)(*(long *)this + 0x240))(this);
  if ((uVar4 & 1) == 0) {
    uVar4 = (**(code **)(*(long *)this + 0x138))(this);
    if ((uVar4 & 1) == 0) {
      local_50[0] = "3.3.3.2.1.22.unit_updatepos";
      CProfile::profileBegin(*(CProfile **)puVar1,"Update","3.3.3.2.1.22.unit_updatepos");
      (**(code **)(*(long *)this + 0xf0))(this,param_1);
      CProfile::profileEnd(*(CProfile **)puVar1,"3.3.3.2.1.22.unit_updatepos");
    }
    else {
      (**(code **)(*(long *)this + 0x340))(this,param_1);
    }
  }
  if (**(int **)(this + 0x18) == 0x120a) {
    Hero::UpdateMoveheart((Hero *)this,param_1);
  }
  if (((((byte)this[0x548] & 1) == 0) && (*(long *)(this + 0x80) != 0)) &&
     (*(long *)(*(long *)(this + 0x80) + 0x80) != 0)) {
    UpdateDefendResult(this,param_1);
    StateManager::Update(*(StateManager **)(this + 0x498),param_1);
    AnimationManager::Update((int)*(undefined8 *)(this + 0x4a0));
    uVar4 = (**(code **)(*(long *)this + 0x1a0))(this);
    if ((((uVar4 & 1) == 0) && (this[0x4f0] == (Unit)0x1)) &&
       (uVar4 = (**(code **)(*(long *)this + 0x250))(this), (uVar4 & 1) == 0)) {
      pUVar5 = this + 0x4d8;
      if ((char)this[0x4ef] < '\0') {
        pUVar5 = *(Unit **)pUVar5;
      }
      (**(code **)(*(long *)this + 0x168))(this,pUVar5);
    }
  }
  uVar4 = Object::HasFlag((Object *)this,0x17,0x80);
  if (((uVar4 & 1) == 0) && (iVar2 = Object::HasFlag((Object *)this,0x17,0x100), iVar2 == 0)) {
    SetUnitAlphaState(this,4,0);
  }
  else {
    iVar2 = SetUnitAlphaState(this,4,1);
    if ((iVar2 != 0) &&
       (uVar3 = CSoundUtility::GetSoundItemByName("sound/sfx_skill_sneak.wav",(SoundEntry *)0x0),
       0 < (int)uVar3)) {
      fVar7 = 1.0;
      if (**(int **)(this + 0x18) == 0x40a) {
        iVar2 = (**(code **)(*(long *)this + 0x350))(this);
        fVar6 = 1.6;
        if (iVar2 < 400) {
          fVar6 = 1.0;
        }
        fVar7 = 1.3;
        if (100 < iVar2 - 300U) {
          fVar7 = fVar6;
        }
      }
      (**(code **)(*(long *)this + 0x78))(local_50,this);
      CSoundUtility::PlaySoundItem
                (uVar3,(vector3d *)local_50,0,
                 *(long *)(this + 8) == *(long *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88),fVar7);
    }
  }
  local_50[0] = "3.3.3.2.1.24.unit_updatedis";
  CProfile::profileBegin(*(CProfile **)puVar1,"Update","3.3.3.2.1.24.unit_updatedis");
  (**(code **)(*(long *)this + 0x1f8))(this);
  CProfile::profileEnd(*(CProfile **)puVar1,"3.3.3.2.1.24.unit_updatedis");
  local_50[0] = "3.3.3.2.1.25.unit_updatemode";
  CProfile::profileBegin(*(CProfile **)puVar1,"Update","3.3.3.2.1.25.unit_updatemode");
  (**(code **)(*(long *)this + 0x28))(this,param_1);
  CProfile::profileEnd(*(CProfile **)puVar1,"3.3.3.2.1.25.unit_updatemode");
  local_50[0] = "3.3.3.2.1.26.unit_updateanim";
  CProfile::profileBegin(*(CProfile **)puVar1,"Update","3.3.3.2.1.26.unit_updateanim");
  (**(code **)(*(long *)this + 0x150))(this,param_1);
  CProfile::profileEnd(*(CProfile **)puVar1,"3.3.3.2.1.26.unit_updateanim");
  local_50[0] = "3.3.3.2.1.27.unit_updateeff";
  CProfile::profileBegin(*(CProfile **)puVar1,"Update","3.3.3.2.1.27.unit_updateeff");
  (**(code **)(*(long *)this + 0x158))(this,param_1);
  CProfile::profileEnd(*(CProfile **)puVar1,"3.3.3.2.1.27.unit_updateeff");
  (**(code **)(*(long *)this + 0x328))(this,param_1);
  if (DAT_100fd5968 != _g_tempBillboardNameHandle) {
    (**(code **)(*(long *)this + 0x288))(this);
  }
  UpdateAlpha(this,param_1);
  BuffDataList::Update((int)*(undefined8 *)(this + 0x5e8));
  return;
}



// ==== Update @ 10012ef8c ====

/* ObjectServer::Update(int) */

void __thiscall ObjectServer::Update(ObjectServer *this,int param_1)

{
  uint uVar1;
  ObjectServer *pOVar2;
  StaticObject *pSVar3;
  EtherealObject *pEVar4;
  ObjectServer *pOVar5;
  bool bVar6;
  long lVar7;
  Unit *pUVar8;
  ObjectMgr *this_00;
  int iVar9;
  code *pcVar10;
  ObjectServer *pOVar11;
  Unit *this_01;
  ObjectServer *pOVar12;
  float fVar13;
  float fVar14;
  float local_88 [2];
  float local_80;
  float afStack_7c [2];
  float local_74;
  
  if (s_enable == '\x01') {
    uVar1 = *(int *)(this + 8) + param_1;
    *(uint *)(this + 8) = uVar1;
    if ((((byte)this[0x10] & 1) != 0) ||
       (*(uint *)(this + 0xc) <= uVar1 || uVar1 + 1000 < *(uint *)(this + 0xc))) {
      lVar7 = SceneMgr::GetTerrainTiled(*(SceneMgr **)(*(long *)PTR_s_instance_100f7db88 + 0x138));
      if ((*(ObjectMgr **)(this + 0x18) != (ObjectMgr *)0x0) &&
         ((lVar7 != 0 && ((*(byte *)(lVar7 + 0x59) & 1) == 0)))) {
        pUVar8 = (Unit *)ObjectMgr::GetHero(*(ObjectMgr **)(this + 0x18));
        if (pUVar8 != (Unit *)0x0) {
          (**(code **)(*(long *)pUVar8 + 0x78))(afStack_7c);
          fVar14 = _MAX_ENTER_RANGE * _MAX_ENTER_RANGE;
          pOVar5 = *(ObjectServer **)(this + 0x20);
joined_r0x00010012f050:
          do {
            if (pOVar5 == this + 0x28) goto LAB_10012f1fc;
            pOVar2 = *(ObjectServer **)(pOVar5 + 8);
            pOVar11 = pOVar5;
            if (*(ObjectServer **)(pOVar5 + 8) == (ObjectServer *)0x0) {
              do {
                pOVar12 = *(ObjectServer **)(pOVar11 + 0x10);
                bVar6 = pOVar11 != *(ObjectServer **)pOVar12;
                pOVar11 = pOVar12;
              } while (bVar6);
            }
            else {
              do {
                pOVar12 = pOVar2;
                pOVar2 = *(ObjectServer **)pOVar12;
              } while (*(ObjectServer **)pOVar12 != (ObjectServer *)0x0);
            }
            this_01 = *(Unit **)(pOVar5 + 0x28);
            pOVar5 = pOVar12;
            if (this_01 != pUVar8) {
              if ((this_01[0xe0] == (Unit)0x1) &&
                 ((*(long *)(this_01 + 0x80) == 0 ||
                  ((*(byte *)(*(long *)(this_01 + 0x80) + 0x132) & 6) == 0)))) {
                DeleteCreature(this,*(ulonglong *)(this_01 + 8));
                goto joined_r0x00010012f050;
              }
              (**(code **)(*(long *)this_01 + 0x78))(local_88,this_01);
              fVar13 = (local_88[0] - afStack_7c[0]) * (local_88[0] - afStack_7c[0]) + 0.0 +
                       (local_80 - local_74) * (local_80 - local_74);
              if (((byte)this_01[0x110] & 1) == 0) {
                iVar9 = **(int **)(this_01 + 0x18);
                this_00 = *(ObjectMgr **)(this + 0x18);
                if (iVar9 == 0x20a) {
                  if (*(float *)(this_00 + 0x118) <= fVar13) goto joined_r0x00010012f050;
                  *(float *)(this_01 + 0x208) = fVar13;
                }
                else if ((*(float *)(this_00 + 0x114) <= fVar13) ||
                        ((*(float *)(this_01 + 0x208) = fVar13, iVar9 == 0x40a &&
                         (((byte)this_01[0x6dd] & 1) == 0)))) {
                  pcVar10 = *(code **)(*(long *)this_01 + 0xf0);
                  iVar9 = param_1;
                  goto LAB_10012f1f4;
                }
                ObjectMgr::AddUnit(this_00,this_01);
                pcVar10 = *(code **)(*(long *)this_01 + 0x98);
                iVar9 = 1;
              }
              else {
                if (fVar14 <= fVar13) {
                  ObjectMgr::RemoveUnit(*(ObjectMgr **)(this + 0x18),this_01);
                  (**(code **)(*(long *)this_01 + 0x98))(this_01,0);
                  if (**(int **)(this_01 + 0x18) == 0x20a) {
                    Player::ResetPlayerMove((Player *)this_01);
                  }
                }
                if ((**(int **)(this_01 + 0x18) != 0x40a) || (((byte)this_01[0x6dd] & 1) != 0))
                goto joined_r0x00010012f050;
                ObjectMgr::RemoveUnit(*(ObjectMgr **)(this + 0x18),this_01);
                pcVar10 = *(code **)(*(long *)this_01 + 0x98);
                iVar9 = 0;
              }
LAB_10012f1f4:
              (*pcVar10)(this_01,iVar9);
            }
          } while( true );
        }
LAB_10012f35c:
        this[0x10] = (ObjectServer)0x0;
        *(uint *)(this + 0xc) = uVar1 + 1000;
      }
    }
  }
  return;
LAB_10012f1fc:
  pOVar5 = *(ObjectServer **)(this + 0x40);
  while (pOVar5 != this + 0x38) {
    pOVar2 = *(ObjectServer **)(pOVar5 + 8);
    pSVar3 = *(StaticObject **)(pOVar5 + 0x10);
    (**(code **)(*(long *)pSVar3 + 0x78))(local_88,pSVar3);
    fVar13 = (local_88[0] - afStack_7c[0]) * (local_88[0] - afStack_7c[0]) + 0.0 +
             (local_80 - local_74) * (local_80 - local_74);
    pOVar5 = pOVar2;
    if (fVar13 <= fVar14) {
      if (((byte)pSVar3[0x648] & 1) == 0) {
        (**(code **)(*(long *)pSVar3 + 0x98))(pSVar3,1);
        ObjectMgr::AddStaticObject(*(ObjectMgr **)(this + 0x18),pSVar3);
      }
    }
    else if ((pSVar3[0x648] != (StaticObject)0x0) && (fVar14 < fVar13)) {
      ObjectMgr::RemoveStaticObject(*(ObjectMgr **)(this + 0x18),pSVar3);
      (**(code **)(*(long *)pSVar3 + 0x98))(pSVar3,0);
    }
  }
  pOVar5 = *(ObjectServer **)(this + 0x58);
joined_r0x00010012f2c0:
  while (pOVar5 != this + 0x50) {
    pOVar2 = *(ObjectServer **)(pOVar5 + 8);
    pEVar4 = *(EtherealObject **)(pOVar5 + 0x10);
    (**(code **)(*(long *)pEVar4 + 0x78))(local_88,pEVar4);
    fVar13 = (local_88[0] - afStack_7c[0]) * (local_88[0] - afStack_7c[0]) + 0.0 +
             (local_80 - local_74) * (local_80 - local_74);
    pOVar5 = pOVar2;
    if (fVar14 < fVar13) goto LAB_10012f34c;
    if (((byte)pEVar4[0x110] & 1) == 0) {
      ObjectMgr::AddEtherealObject(*(ObjectMgr **)(this + 0x18),pEVar4);
      goto LAB_10012f2d8;
    }
  }
  goto LAB_10012f35c;
LAB_10012f34c:
  if ((pEVar4[0x110] != (EtherealObject)0x0) && (fVar14 < fVar13)) {
    ObjectMgr::RemoveEtherealObject(*(ObjectMgr **)(this + 0x18),pEVar4);
LAB_10012f2d8:
    (**(code **)(*(long *)pEVar4 + 0x98))(pEVar4,fVar13 <= fVar14);
  }
  goto joined_r0x00010012f2c0;
}



// ==== FUN_1001054e4 @ 1001054e4 ====

void FUN_1001054e4(undefined4 param_1,long param_2)

{
  *(undefined4 *)(param_2 + 0x318) = param_1;
  return;
}



