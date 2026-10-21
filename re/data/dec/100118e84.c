// ==== IsHostile @ 100118e84 ====

/* Hero::IsHostile(Unit*) */

ulong __thiscall Hero::IsHostile(Hero *this,Unit *param_1)

{
  int iVar1;
  long lVar2;
  CTableCache *pCVar3;
  ulong uVar4;
  long *plVar5;
  long *plVar6;
  
  if (param_1 == (Unit *)0x0) {
LAB_100118f68:
    uVar4 = 0;
  }
  else {
    if (((**(uint **)(param_1 + 0x18) ^ 0xffffffff) & 0x20a) != 0) goto LAB_100119010;
    iVar1 = Object::HasFlag((Object *)this,0x43,8);
    if (((iVar1 == 0) || (iVar1 = Object::HasFlag((Object *)param_1,0x43,8), iVar1 == 0)) ||
       (*(long *)(param_1 + 8) != *(long *)(this + 0x8638))) {
      if (((this != (Hero *)0x0) && (param_1 != (Unit *)this)) &&
         ((((**(uint **)(param_1 + 0x18) ^ 0xffffffff) & 0x20a) == 0 &&
          ((*(uint *)(*(long *)(this + 0x18) + 0x108) != 0 &&
           ((*(uint **)(param_1 + 0x18))[0x42] == *(uint *)(*(long *)(this + 0x18) + 0x108))))))) {
        lVar2 = *(long *)(this + 0x89e8);
        if (lVar2 == 0) {
          pCVar3 = DatabaseMgr::GetTable<MapInfo>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
          lVar2 = (**(code **)(*(long *)pCVar3 + 0x38))(pCVar3,*(undefined4 *)(this + 0x1c4));
          *(long *)(this + 0x89e8) = lVar2;
          if (lVar2 == 0) goto LAB_100118f70;
        }
        if (*(int *)(lVar2 + 8) == 1) goto LAB_100118f68;
      }
LAB_100118f70:
      if (*(long *)(this + 0x8918) != 0) {
        plVar5 = (long *)(*(long *)(this + 0x8918) + 0x38);
        plVar6 = (long *)*plVar5;
        if (plVar6 != (long *)0x0) {
          do {
            while ((ulong)plVar6[4] <= *(ulong *)(param_1 + 8)) {
              if (*(ulong *)(param_1 + 8) <= (ulong)plVar6[4]) {
                if (plVar6 != plVar5) {
                  return (ulong)(*(int *)(this + 0x3b8) != *(int *)(param_1 + 0x3b8));
                }
                goto LAB_100118fcc;
              }
              plVar6 = (long *)plVar6[1];
              if (plVar6 == (long *)0x0) goto LAB_100118fcc;
            }
            plVar6 = (long *)*plVar6;
          } while (plVar6 != (long *)0x0);
        }
      }
LAB_100118fcc:
      iVar1 = Object::HasFlag((Object *)this,0x43,2);
      if (((iVar1 == 0) || (uVar4 = Object::HasFlag((Object *)param_1,0x43,2), (uVar4 & 1) == 0)) &&
         ((*(int *)(param_1 + 0x3b8) < 4 || (*(int *)(this + 0x3b8) == *(int *)(param_1 + 0x3b8)))))
      {
LAB_100119010:
        uVar4 = Unit::IsHostile((Unit *)this,param_1);
        return uVar4;
      }
    }
    uVar4 = 1;
  }
  return uVar4;
}
