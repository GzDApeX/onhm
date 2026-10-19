// ==== CastSpellAutoInteractive @ 100113e04 ====

/* Hero::CastSpellAutoInteractive(unsigned int) */

void __thiscall Hero::CastSpellAutoInteractive(Hero *this,uint param_1)

{
  Unit *pUVar1;
  undefined8 uVar2;
  char *pcVar3;
  uint uVar4;
  ulonglong uVar5;
  long *plVar6;
  long lVar7;
  undefined4 local_3c [2];
  undefined4 local_34;
  
  if (param_1 == 4) {
    pUVar1 = (Unit *)_GetNextCombatSwitchTarget(this,60.0);
    if (pUVar1 == (Unit *)0x0) {
      return;
    }
    lVar7 = Unit::GetTarget((Unit *)this);
    if ((lVar7 != 0) && (((**(uint **)(lVar7 + 0x18) ^ 0xffffffff) & 0x12) != 0)) {
      (**(code **)(*(long *)this + 0x268))(this,lVar7);
    }
    (**(code **)(*(long *)this + 0x200))(this,pUVar1);
    if (((**(uint **)(pUVar1 + 0x18) ^ 0xffffffff) & 0x12) == 0) {
      return;
    }
    CGameSession::SendChangeTarget(*(CGameSession **)PTR_s_instance_100f7da70,pUVar1);
    return;
  }
  if (param_1 == 9) {
    SwitchFriendlyTargetFromInput(this);
    return;
  }
  uVar2 = CanCast(this,param_1,false);
  uVar4 = (uint)uVar2;
  RuntimeSample::ObserveCastError(param_1,uVar4);
  if ((uVar4 & 0xffff) == 0x8000) {
    plVar6 = *(long **)(this + 0x87b8);
    do {
      plVar6 = (long *)((long)plVar6 + 8);
      do {
        plVar6 = (long *)*plVar6;
      } while (param_1 < *(uint *)(plVar6 + 4));
    } while (*(uint *)(plVar6 + 4) < param_1);
    lVar7 = plVar6[5];
    if (((*(byte *)(lVar7 + 0x84) >> 3 & 1) != 0) &&
       (uVar4 = *(uint *)(lVar7 + 0xa4), (uVar4 & 0xfffffffd) != 0)) {
      *(undefined4 *)(this + 0x7f08) = 0;
      *(undefined8 *)(this + 0x7f10) = 0;
      *(undefined4 *)(this + 0x7f1c) = 0xffffffff;
      if ((double)ABS(*(float *)(this + 0x14c)) < DAT_100d091e0) {
        (**(code **)(*(long *)this + 0x58))(0,this);
        uVar4 = *(uint *)(lVar7 + 0xa4);
      }
      if ((4 < uVar4 || (1 << (ulong)(uVar4 & 0x1f) & 0x15U) == 0) && (*(int *)(lVar7 + 0x6c) != 0))
      {
        StartAutoInteractive(this,*(ulonglong *)(this + 0x508),param_1);
        return;
      }
    }
    CastSpell(this,param_1,0);
    return;
  }
  if ((uVar4 != 0x800a) && (uVar4 != 0x8006)) {
    if ((param_1 != 0x17) && ((param_1 != 0x39 && (param_1 != 0x71e)))) {
      SfxUI::Play2DSfx(4,0,0);
    }
    pcVar3 = (char *)GetSpellErrorMsg(uVar2);
    ReportError(pcVar3,0);
    return;
  }
  *(undefined4 *)(this + 0x7f08) = 0;
  *(undefined8 *)(this + 0x7f10) = 0;
  *(undefined4 *)(this + 0x7f1c) = 0xffffffff;
  if (DAT_100d091e0 <= (double)ABS(*(float *)(this + 0x14c))) {
    return;
  }
  LocatableObject::GetSpeedDirection();
  local_3c[0] = 0;
  local_34 = 0;
  (**(code **)(*(long *)this + 0x50))(this,local_3c);
  plVar6 = *(long **)(this + 0x87b8);
  do {
    plVar6 = (long *)((long)plVar6 + 8);
    do {
      plVar6 = (long *)*plVar6;
    } while (param_1 < *(uint *)(plVar6 + 4));
  } while (*(uint *)(plVar6 + 4) < param_1);
  if ((*(uint *)(plVar6[5] + 0xa4) & 0xfffffffd) == 0) {
    CGameSession::SendPlayerState(*(CGameSession **)PTR_s_instance_100f7da70,8,this,true);
  }
  else {
    uVar5 = *(ulonglong *)(this + 0x508);
    if (*(uint *)(plVar6[5] + 0xa4) != 4 || uVar5 != 0) goto LAB_100113fd0;
  }
  uVar5 = *(ulonglong *)(this + 8);
LAB_100113fd0:
  StartAutoInteractive(this,uVar5,param_1);
  return;
}
