// ==== CanAttack @ 100119038 ====

/* Hero::CanAttack(Unit*) */

undefined8 __thiscall Hero::CanAttack(Hero *this,Unit *param_1)

{
  int iVar1;
  CTableCache *pCVar2;
  undefined8 uVar3;
  long lVar4;
  
  if (((param_1 != (Unit *)0x0) &&
      ((((((**(uint **)(param_1 + 0x18) ^ 0xffffffff) & 0x20a) != 0 ||
         (iVar1 = Object::HasFlag((Object *)this,0x43,8), iVar1 == 0)) ||
        (iVar1 = Object::HasFlag((Object *)param_1,0x43,8), iVar1 == 0)) ||
       (*(long *)(param_1 + 8) != *(long *)(this + 0x8638))))) &&
     ((((this != (Hero *)0x0 && (param_1 != (Unit *)this)) &&
       (((**(uint **)(param_1 + 0x18) ^ 0xffffffff) & 0x20a) == 0)) &&
      ((*(uint *)(*(long *)(this + 0x18) + 0x108) != 0 &&
       ((*(uint **)(param_1 + 0x18))[0x42] == *(uint *)(*(long *)(this + 0x18) + 0x108))))))) {
    lVar4 = *(long *)(this + 0x89e8);
    if (lVar4 == 0) {
      pCVar2 = DatabaseMgr::GetTable<MapInfo>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
      lVar4 = (**(code **)(*(long *)pCVar2 + 0x38))(pCVar2,*(undefined4 *)(this + 0x1c4));
      *(long *)(this + 0x89e8) = lVar4;
      if (lVar4 == 0) goto LAB_100119158;
    }
    if (*(int *)(lVar4 + 8) == 1) {
      return 0;
    }
  }
LAB_100119158:
  uVar3 = Unit::CanAttack((Unit *)this,param_1);
  return uVar3;
}
