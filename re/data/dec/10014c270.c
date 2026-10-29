// ==== StartRangeAttack @ 10014c270 ====

/* Unit::StartRangeAttack(unsigned int) */

void __thiscall Unit::StartRangeAttack(Unit *this,uint param_1)

{
  undefined *puVar1;
  uint uVar2;
  int iVar3;
  ulong uVar4;
  CTableCache *pCVar5;
  float fVar6;
  float fVar7;
  SpellVisualState aSStack_f8 [32];
  uint local_d8;
  void *local_c8;
  char local_b1;
  undefined8 local_b0;
  undefined4 local_a8;
  void *local_80;
  char local_69;
  void *local_68;
  char local_51;
  vector3d avStack_4c [12];
  
  uVar4 = (**(code **)(*(long *)this + 0x240))();
  if ((uVar4 & 1) == 0) {
    MoveBase::Reset(*(MoveBase **)(this + 0x600));
    local_b0 = 0;
    local_a8 = 0;
    (**(code **)(*(long *)this + 0x50))(this,&local_b0);
    if (*(int *)(this + 0x574) != 2) {
      if ((param_1 == 0x51) || (param_1 == 0)) {
        uVar2 = CSoundUtility::GetSoundItemByName
                          ("sound/sfx_weapon_arrow_drawn_1.wav",(SoundEntry *)0x0);
        if (0 < (int)uVar2) {
          fVar7 = 1.0;
          if (**(int **)(this + 0x18) == 0x40a) {
            iVar3 = (**(code **)(*(long *)this + 0x350))(this);
            fVar6 = 1.6;
            if (iVar3 < 400) {
              fVar6 = 1.0;
            }
            fVar7 = 1.3;
            if (100 < iVar3 - 300U) {
              fVar7 = fVar6;
            }
          }
          (**(code **)(*(long *)this + 0x78))(&local_b0,this);
          CSoundUtility::PlaySoundItem
                    (uVar2,(vector3d *)&local_b0,0,
                     *(long *)(this + 8) == *(long *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88),
                     fVar7);
        }
      }
      else {
        SpellVisual::SpellVisual((SpellVisual *)&local_b0);
        puVar1 = PTR_s_instance_100f7da60;
        pCVar5 = DatabaseMgr::GetTable<SpellVisual>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
        iVar3 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,param_1,&local_b0);
        if (iVar3 != 0) {
          SpellVisualState::SpellVisualState(aSStack_f8);
          pCVar5 = DatabaseMgr::GetTable<SpellVisualState>(*(DatabaseMgr **)puVar1);
          iVar3 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,local_b0._4_4_,aSStack_f8);
          if ((iVar3 != 0) && (0 < (int)local_d8)) {
            fVar7 = 1.0;
            if (**(int **)(this + 0x18) == 0x40a) {
              iVar3 = (**(code **)(*(long *)this + 0x350))(this);
              if (iVar3 - 300U < 0x65) {
                fVar7 = 1.3;
              }
              else {
                fVar7 = 1.6;
                if (iVar3 < 400) {
                  fVar7 = 1.0;
                }
              }
            }
            (**(code **)(*(long *)this + 0x78))(avStack_4c,this);
            CSoundUtility::PlaySoundItem
                      (local_d8,avStack_4c,0,
                       *(long *)(this + 8) == *(long *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88),
                       fVar7);
          }
          if (local_b1 < '\0') {
            operator_delete(local_c8);
          }
        }
        if (local_51 < '\0') {
          operator_delete(local_68);
        }
        if (local_69 < '\0') {
          operator_delete(local_80);
        }
      }
    }
    StateManager::SetState(*(StateManager **)(this + 0x498),0x68,0);
    EnableRangeAttack(this);
  }
  return;
}
