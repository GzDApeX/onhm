// ==== CastSpell @ 10010f0bc ====

/* Hero::CastSpell(unsigned int, unsigned long long) */

void __thiscall Hero::CastSpell(Hero *this,uint param_1,ulonglong param_2)

{
  undefined *puVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  Unit *pUVar5;
  undefined8 uVar6;
  char *pcVar7;
  long lVar8;
  long *plVar9;
  CGameSession *this_00;
  uint *puVar10;
  undefined8 local_50;
  undefined4 local_48;
  
  if (param_1 == 4) {
    pUVar5 = (Unit *)_GetNextCombatSwitchTarget(this,60.0);
    if (pUVar5 != (Unit *)0x0) {
      lVar8 = Unit::GetTarget((Unit *)this);
      if ((lVar8 != 0) && (((**(uint **)(lVar8 + 0x18) ^ 0xffffffff) & 0x12) != 0)) {
        (**(code **)(*(long *)this + 0x268))(this,lVar8);
      }
      (**(code **)(*(long *)this + 0x200))(this,pUVar5);
      if (((**(uint **)(pUVar5 + 0x18) ^ 0xffffffff) & 0x12) != 0) {
        CGameSession::SendChangeTarget(*(CGameSession **)PTR_s_instance_100f7da70,pUVar5);
        return;
      }
    }
  }
  else {
    if (param_1 == 9) {
      SwitchFriendlyTargetFromInput(this);
      return;
    }
    uVar6 = CanCast(this,param_1,false);
    uVar4 = (uint)uVar6;
    RuntimeSample::ObserveCastError(param_1,uVar4);
    if ((uVar4 & 0xffff) == 0x8000) {
      for (plVar9 = *(long **)(*(long *)(this + 0x87b8) + 8); plVar9 != (long *)0x0;
          plVar9 = (long *)plVar9[1]) {
        while (param_1 < *(uint *)(plVar9 + 4)) {
          plVar9 = (long *)*plVar9;
          if (plVar9 == (long *)0x0) goto LAB_10010f2c4;
        }
        if (param_1 <= *(uint *)(plVar9 + 4)) {
          if (plVar9 != (long *)(*(long *)(this + 0x87b8) + 8)) {
            puVar10 = (uint *)plVar9[5];
            goto LAB_10010f2c8;
          }
          break;
        }
      }
LAB_10010f2c4:
      puVar10 = (uint *)0x0;
LAB_10010f2c8:
      uVar4 = puVar10[0x36];
      if ((uVar4 >> 3 & 1) != 0) {
        CastSpellToItem(this,param_1,(Item *)0x0);
        return;
      }
      if ((((byte)puVar10[0x21] >> 3 & 1) != 0) || ((puVar10[0x29] & 0xfffffffd) != 0)) {
        *(undefined4 *)(this + 0x7f08) = 0;
        *(undefined8 *)(this + 0x7f10) = 0;
        *(undefined4 *)(this + 0x7f1c) = 0xffffffff;
        uVar4 = puVar10[0x36];
      }
      if ((uVar4 >> 0x13 & 1) == 0) {
        bVar2 = false;
      }
      else {
        lVar8 = BuffDataList::getItemDataBySpellId(*(BuffDataList **)(this + 0x5e8),*puVar10);
        bVar2 = lVar8 != 0;
      }
      if (param_2 == 0) {
        lVar8 = Unit::GetTarget((Unit *)this);
        if (lVar8 == 0) {
          param_2 = 0;
        }
        else {
          param_2 = *(ulonglong *)(lVar8 + 8);
        }
      }
      _printf("Class %u Cast Spell %u\n");
      uVar4 = 0;
      if (*(long *)(this + 0xa8) != 0) {
        uVar4 = *(uint *)(*(long *)(this + 0xa8) + 0x38);
      }
      if ((uVar4 != param_1 && !bVar2) && (this[0x94] == (Hero)0x1)) {
        (**(code **)(*(long *)this + 0xb8))(this,1);
      }
      puVar1 = PTR_s_instance_100f7da70;
      CGameSession::SendSpellCast(*(CGameSession **)PTR_s_instance_100f7da70,param_1,param_2);
      iVar3 = (**(code **)(**(long **)(*(long *)PTR_s_instance_100f7db78 + 0x310) + 0xa0))();
      if (iVar3 != 0) {
        this_00 = *(CGameSession **)puVar1;
        lVar8 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        CGameSession::SendRequestPlayerAttribute(this_00,*(ulonglong *)(lVar8 + 8));
      }
      if (((byte)puVar10[0x21] >> 3 & 1) == 0) {
        if (bVar2) {
          return;
        }
      }
      else {
        uVar4 = (**(code **)(*(long *)this + 0x250))(this);
        if ((uVar4 & 1) != 0 || bVar2) {
          return;
        }
      }
      local_50 = 0;
      local_48 = 0;
      SpellEffectMgr::AddSpellEffect
                (*(SpellEffectMgr **)PTR_s_instance_100f7db08,*(undefined8 *)(this + 8),
                 puVar10[0x25],0,&local_50);
    }
    else {
      if (uVar4 == 0x800a) {
        *(undefined4 *)(this + 0x7f08) = 0;
        *(undefined8 *)(this + 0x7f10) = 0;
        *(undefined4 *)(this + 0x7f1c) = 0xffffffff;
        (**(code **)(*(long *)this + 0x58))(0,this);
        StartAutoInteractive(this,*(ulonglong *)(this + 0x508),param_1);
        return;
      }
      pcVar7 = (char *)GetErrorMessage(uVar6);
      ReportError(pcVar7,0);
      if (((param_1 != 0x17) && (param_1 != 0x39)) && (param_1 != 0x71e)) {
        SfxUI::Play2DSfx(4,0,0);
        return;
      }
    }
  }
  return;
}
