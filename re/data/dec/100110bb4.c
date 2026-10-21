// ==== BeginAirAutorun @ 100110bb4 ====

/* Hero::BeginAirAutorun() */

void __thiscall Hero::BeginAirAutorun(Hero *this)

{
  int iVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  int iVar5;
  ulong uVar6;
  byte bVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float local_1bc;
  float local_1b8;
  float local_1b4;
  undefined **local_1b0;
  undefined8 local_1a8;
  undefined8 uStack_1a0;
  undefined8 local_198;
  undefined8 uStack_190;
  undefined8 local_188;
  undefined2 local_180;
  long local_78;
  
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (((((*(int *)(this + 0x7eec) != 0) && (*(int *)(this + 0x7ef0) != 0)) &&
       (((byte)this[0x7efc] & 1) == 0)) &&
      ((uVar6 = Unit::IsForceMoving((Unit *)this), (uVar6 & 1) == 0 &&
       (uVar6 = (**(code **)(*(long *)this + 0x240))(this), (uVar6 & 1) == 0)))) &&
     ((uVar6 = (**(code **)(*(long *)this + 0x128))(this), (uVar6 & 1) == 0 &&
      ((uVar6 = (**(code **)(*(long *)this + 0x130))(this), (uVar6 & 1) == 0 &&
       (uVar6 = (**(code **)(*(long *)this + 0x138))(this), (uVar6 & 1) == 0)))))) {
    (**(code **)(*(long *)this + 0x78))(&local_1bc,this);
    fVar9 = *(float *)(this + 0x144);
    fVar17 = fVar9 * *(float *)(this + 0x138) * 1000.0;
    fVar8 = ABS(fVar17);
    bVar2 = false;
    bVar3 = false;
    bVar4 = false;
    if (!NAN(fVar17)) {
      bVar2 = false;
      bVar3 = false;
      bVar4 = true;
      if (!NAN(fVar8)) {
        bVar2 = fVar8 < 1e+08;
        bVar3 = fVar8 == 1e+08;
        bVar4 = false;
      }
    }
    if (bVar3 || bVar2 != bVar4) {
      fVar8 = 0.5;
      if (fVar17 < 0.0) {
        fVar8 = -0.5;
      }
      fVar16 = fVar9 * *(float *)(this + 0x13c) * 1000.0;
      fVar12 = ABS(fVar16);
      bVar2 = false;
      bVar3 = false;
      bVar4 = false;
      if (!NAN(fVar16)) {
        bVar2 = false;
        bVar3 = false;
        bVar4 = true;
        if (!NAN(fVar12)) {
          bVar2 = fVar12 < 1e+08;
          bVar3 = fVar12 == 1e+08;
          bVar4 = false;
        }
      }
      if (bVar3 || bVar2 != bVar4) {
        fVar12 = 0.5;
        if (fVar16 < 0.0) {
          fVar12 = -0.5;
        }
        fVar19 = fVar9 * *(float *)(this + 0x140) * 1000.0;
        fVar9 = ABS(fVar19);
        bVar2 = false;
        bVar3 = false;
        bVar4 = false;
        if (!NAN(fVar19)) {
          bVar2 = false;
          bVar3 = false;
          bVar4 = true;
          if (!NAN(fVar9)) {
            bVar2 = fVar9 < 1e+08;
            bVar3 = fVar9 == 1e+08;
            bVar4 = false;
          }
        }
        if (bVar3 || bVar2 != bVar4) {
          fVar9 = 0.5;
          if (fVar19 < 0.0) {
            fVar9 = -0.5;
          }
          fVar18 = *(float *)(this + 0x14c) * 1000.0;
          if ((!NAN(fVar18)) && (ABS(fVar18) <= 1e+08)) {
            fVar10 = 0.5;
            if (fVar18 < 0.0) {
              fVar10 = -0.5;
            }
            fVar11 = local_1bc * 1000.0;
            if ((!NAN(fVar11)) && (ABS(fVar11) <= 1e+08)) {
              fVar13 = 0.5;
              if (fVar11 < 0.0) {
                fVar13 = -0.5;
              }
              fVar14 = local_1b8 * 1000.0;
              if ((!NAN(fVar14)) && (ABS(fVar14) <= 1e+08)) {
                fVar15 = 0.5;
                if (fVar14 < 0.0) {
                  fVar15 = -0.5;
                }
                fVar20 = local_1b4 * 1000.0;
                if ((!NAN(fVar20)) && (ABS(fVar20) <= 1e+08)) {
                  bVar7 = 0x3f;
                  if (fVar20 < 0.0) {
                    bVar7 = 0xbf;
                  }
                  iVar5 = System::GetAppTime();
                  iVar1 = *(int *)(this + 0x7ef4);
                  local_188 = 0;
                  uStack_190 = 0;
                  local_198 = 0;
                  uStack_1a0 = 0;
                  local_1a8 = 0;
                  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
                  local_1b0 = &PTR_FUN_100e709f8;
                  local_180 = 0xae0;
                  FUN_100032b6c(&local_1b0,*(undefined4 *)(this + 0x7eec));
                  FUN_100032b6c(&local_1b0,3);
                  FUN_100032b6c(&local_1b0,iVar5 - iVar1);
                  FUN_100032b6c(&local_1b0,(int)(fVar17 + fVar8));
                  FUN_100032b6c(&local_1b0,(int)(fVar16 + fVar12));
                  FUN_100032b6c(&local_1b0,(int)(fVar19 + fVar9));
                  FUN_100032b6c(&local_1b0,(int)(fVar18 + fVar10));
                  FUN_100032b6c(&local_1b0,*(undefined4 *)(this + 0x7ef8));
                  FUN_100032b6c(&local_1b0,(int)(fVar11 + fVar13));
                  FUN_100032b6c(&local_1b0,(int)(fVar14 + fVar15));
                  FUN_100032b6c(&local_1b0,(int)(fVar20 + (float)((uint)bVar7 << 0x18)));
                  CClientSession::SendPacket
                            (*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_1b0);
                  this[0x7efc] = (Hero)0x1;
                  FUN_10001c84c(&local_1b0);
                }
              }
            }
          }
        }
      }
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_78) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
