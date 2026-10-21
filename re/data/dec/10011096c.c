// ==== BeginAirAutorunAirborne @ 10011096c ====

/* Hero::BeginAirAutorunAirborne(unsigned int, char const*) */

void Hero::BeginAirAutorunAirborne(uint param_1,char *param_2)

{
  undefined4 uVar1;
  Unit *this;
  ulong uVar2;
  long lVar3;
  int iVar4;
  undefined **local_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined2 local_140;
  long local_38;
  
  this = (Unit *)(ulong)param_1;
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar2 = Unit::IsForceMoving(this);
  if (((((uVar2 & 1) == 0) && (uVar2 = (**(code **)(*(long *)this + 0x240))(this), (uVar2 & 1) == 0)
       ) && (uVar2 = (**(code **)(*(long *)this + 0x128))(this), (uVar2 & 1) == 0)) &&
     (((uVar2 = (**(code **)(*(long *)this + 0x130))(this), (uVar2 & 1) == 0 &&
       (uVar2 = (**(code **)(*(long *)this + 0x138))(this), (uVar2 & 1) == 0)) &&
      ((lVar3 = Unit::GetWaterInfo(this), *(int *)(lVar3 + 8) != 2 &&
       (((byte)this[0x7efd] & 1) == 0)))))) {
    iVar4 = 1;
    this[0x7efd] = (Unit)0x1;
    if (1 < *(int *)(this + 0x7ee8) + 1U) {
      iVar4 = *(int *)(this + 0x7ee8) + 1;
    }
    *(int *)(this + 0x7ee8) = iVar4;
    *(int *)(this + 0x7eec) = iVar4;
    *(undefined4 *)(this + 0x7ef0) = 7000;
    uVar1 = System::GetAppTime();
    *(undefined4 *)(this + 0x7ef4) = uVar1;
    *(int *)(this + 0x7ef8) = (int)param_2;
    this[0x7efc] = (Unit)0x0;
    local_148 = 0;
    uStack_150 = 0;
    local_158 = 0;
    uStack_160 = 0;
    local_168 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_170 = &PTR_FUN_100e709f8;
    local_140 = 0xae2;
    FUN_100032b6c(&local_170,*(undefined4 *)(this + 0x7eec));
    CClientSession::SendPacket
              (*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_170);
    FUN_10001c84c(&local_170);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
