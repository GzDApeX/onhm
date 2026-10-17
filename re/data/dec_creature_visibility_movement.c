// ==== SetInCombat @ 1001500ac ====

/* Unit::SetInCombat(bool) */

void __thiscall Unit::SetInCombat(Unit *this,bool param_1)

{
  long lVar1;
  int iVar2;
  char *pcVar3;
  ulong uVar4;
  uint uVar5;
  float fVar6;
  float fVar7;
  vector3d avStack_3c [12];
  
  if (param_1 == ((*(uint *)(this + 0x578) & 2) == 0)) {
    if (param_1) {
      lVar1 = 0x454;
      if (this[0x94] == (Unit)0x0) {
        lVar1 = 0x3fc;
      }
      uVar5 = *(uint *)(this + lVar1);
      if (0 < (int)uVar5) {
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
        (**(code **)(*(long *)this + 0x78))(avStack_3c,this);
        CSoundUtility::PlaySoundItem
                  (uVar5,avStack_3c,0,
                   *(long *)(this + 8) == *(long *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88),fVar7)
        ;
      }
      if (**(int **)(this + 0x18) == 0x120a) {
        pcVar3 = (char *)CStringManager::GetString(0x554);
        Hero::ReportError(pcVar3,0);
      }
      *(uint *)(this + 0x578) = *(uint *)(this + 0x578) | 2;
      return;
    }
    this[0x3be] = (Unit)0x1;
    if ((**(int **)(this + 0x18) == 0x120a) &&
       (uVar4 = (**(code **)(*(long *)this + 0x240))(this), (uVar4 & 1) == 0)) {
      pcVar3 = (char *)CStringManager::GetString(0x555);
      Hero::ReportError(pcVar3,0);
    }
    *(uint *)(this + 0x578) = *(uint *)(this + 0x578) & 0xfffffffd;
  }
  else {
    uVar5 = 2;
    if (!param_1) {
      uVar5 = 0;
    }
    *(uint *)(this + 0x578) = *(uint *)(this + 0x578) & 0xfffffffd | uVar5;
    if (param_1) {
      return;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x000100150260. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)this + 0x198))(this);
  return;
}



// ==== StopAttack @ 1001500a4 ====

/* Unit::StopAttack() */

void __thiscall Unit::StopAttack(Unit *this)

{
  *(undefined4 *)(this + 0x574) = 0;
  return;
}



// ==== Init @ 100149b64 ====

/* Unit::Init() */

void __thiscall Unit::Init(Unit *this)

{
  void *pvVar1;
  long lVar2;
  void *pvVar3;
  undefined8 local_50;
  undefined4 local_48;
  
  local_50 = 0;
  local_48 = 0;
  (**(code **)(*(long *)this + 0x50))(this,&local_50);
  (**(code **)(*(long *)this + 200))(this);
  pvVar3 = *(void **)(this + 0x518);
  if ((ulong)(*(long *)(this + 0x528) - (long)pvVar3) < 0x40) {
    lVar2 = *(long *)(this + 0x520);
    pvVar1 = operator_new(0x40);
    _memcpy(pvVar1,pvVar3,lVar2 - (long)pvVar3);
    *(void **)(this + 0x518) = pvVar1;
    *(long *)(this + 0x520) = (long)pvVar1 + (lVar2 - (long)pvVar3);
    *(long *)(this + 0x528) = (long)pvVar1 + 0x40;
    if (pvVar3 != (void *)0x0) {
      operator_delete(pvVar3);
    }
  }
  *(undefined4 *)(this + 0x568) = 150000;
  this[0x570] = (Unit)0x1;
  (**(code **)(*(long *)this + 0x170))(0x40000000,this);
  return;
}



// ==== SendPlayerState @ 10003c608 ====

/* CGameSession::SendPlayerState(int, Hero*, bool) */

void __thiscall
CGameSession::SendPlayerState(CGameSession *this,int param_1,Hero *param_2,bool param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  undefined **local_190;
  undefined8 local_188;
  undefined1 *puStack_180;
  undefined8 uStack_178;
  undefined2 uStack_170;
  undefined6 local_16e;
  undefined2 uStack_168;
  undefined6 uStack_166;
  short sStack_160;
  undefined1 auStack_15c [260];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  uStack_166 = 0;
  sStack_160 = 0;
  uStack_168 = 0;
  uStack_170 = 0;
  local_16e = 0;
  uStack_178 = 0;
  puStack_180 = (undefined1 *)0x0;
  local_188 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_190 = &PTR_FUN_100e709f8;
  Unit::InitMoveInfo((Unit *)param_2,(MoveInfo *)(param_2 + 0x7f28));
  if (param_3) {
    uVar1 = param_1 & 0x7f8;
    uVar3 = uVar1 - 0xa0;
    if (uVar1 < 0xa8) {
      uVar3 = uVar1;
    }
    if (uVar3 - 0x28 < 0x28) goto LAB_10003c76c;
  }
  else {
    iVar2 = (**(code **)(*(long *)param_2 + 0x130))(param_2);
    uVar3 = 0x20;
    if (iVar2 == 0) {
      uVar3 = 0x28;
    }
  }
  uVar3 = uVar3 - 8 >> 3;
  if (uVar3 < 9) {
    if (uVar3 - 2 < 2) {
      sStack_160 = 0x223;
    }
    else {
      if (uVar3 == 0) goto LAB_10003c738;
      if (uVar3 == 4) {
        sStack_160 = 0x22a;
      }
    }
  }
  else if (uVar3 - 0xb < 2) {
LAB_10003c738:
    sStack_160 = 0x224;
  }
  else if (uVar3 == 9) {
    if ((param_1 & 7U) == 5) goto LAB_10003c738;
    sStack_160 = 0x22c;
  }
  else if (uVar3 == 0xd) {
    sStack_160 = 0x22b;
  }
  MoveInfo::write((MoveInfo *)(param_2 + 0x7f28),(INetPacket *)&local_190);
  if (sStack_160 != 0) {
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
    *(undefined4 *)(param_2 + 0x7f20) = 0;
    *(undefined4 *)(param_2 + 0x7f00) = 0;
  }
LAB_10003c76c:
  local_190 = &PTR_FUN_100e709f8;
  if ((puStack_180 != (undefined1 *)0x0) && (puStack_180 != auStack_15c)) {
    operator_delete__(puStack_180);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ==== SendStartTurn @ 10003c4e8 ====

/* CGameSession::SendStartTurn(Hero*) */

void __thiscall CGameSession::SendStartTurn(CGameSession *this,Hero *param_1)

{
  undefined **local_180;
  undefined8 local_178;
  undefined1 *puStack_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined2 local_150;
  undefined1 auStack_14c [260];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_158 = 0;
  uStack_160 = 0;
  local_168 = 0;
  puStack_170 = (undefined1 *)0x0;
  local_178 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_180 = &PTR_FUN_100e709f8;
  local_150 = 0x229;
  Unit::InitMoveInfo((Unit *)param_1,(MoveInfo *)(param_1 + 0x7f28));
  MoveInfo::write((MoveInfo *)(param_1 + 0x7f28),(INetPacket *)&local_180);
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_180);
  *(undefined4 *)(param_1 + 0x7f00) = 0;
  *(undefined4 *)(param_1 + 0x7f20) = 0;
  local_180 = &PTR_FUN_100e709f8;
  if ((puStack_170 != (undefined1 *)0x0) && (puStack_170 != auStack_14c)) {
    operator_delete__(puStack_170);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



