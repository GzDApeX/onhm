// ==== UpdateDisplay @ 100105094 ====

/* Creature::UpdateDisplay() */

void __thiscall Creature::UpdateDisplay(Creature *this)

{
  int iVar1;
  EffectImpl *this_00;
  long *plVar2;
  long lVar3;
  undefined4 local_68;
  uint uStack_64;
  long **local_60;
  undefined4 *puStack_58;
  Creature *local_50;
  long *local_48;
  
  if (((((byte)this[0x578] >> 3 & 1) != 0) &&
      (iVar1 = *(int *)(*(long *)(this + 0x18) + 0x18), iVar1 != 0)) &&
     (*(int *)(this + 0x6d8) != iVar1)) {
    if (*(int *)(this + 0x6d8) != 0) {
      (**(code **)(*(long *)(this + 0x20) + 0x100))(this + 0x20);
      *(undefined4 *)(this + 0xa4) = 0;
    }
    *(int *)(this + 0x6d8) = iVar1;
    (**(code **)(*(long *)this + 0x2a0))(this,0);
    Unit::LoadSoundSolution((Unit *)this);
    (**(code **)(*(long *)(this + 0x20) + 0xf8))
              (this + 0x20,
               *(undefined8 *)
                (*(long *)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x138) + 0x18) + 8));
    *(undefined8 *)(this + 0x750) = *(undefined8 *)(this + 0x748);
    lVar3 = 8;
    do {
      if (((*(long *)(this + 0x80) != 0) &&
          (this_00 = *(EffectImpl **)(*(long *)(this + 0x80) + lVar3 * 8),
          this_00 != (EffectImpl *)0x0)) && (iVar1 = EffectImpl::GetSoundID(this_00), iVar1 != 0)) {
        uStack_64 = (int)lVar3 - 2;
        local_68 = 0;
        local_48 = *(long **)(this + 0x750);
        local_60 = &local_48;
        puStack_58 = &local_68;
        local_50 = this + 0x748;
        if (local_48 < *(long **)(this + 0x758)) {
          *local_48 = (ulong)uStack_64 << 0x20;
          plVar2 = local_48 + 1;
        }
        else {
          FUN_100015a00(&local_60);
          plVar2 = local_48;
        }
        *(long **)(this + 0x750) = plVar2;
      }
      lVar3 = lVar3 + 1;
    } while (lVar3 != 0xe);
  }
  return;
}



// ==== Creature @ 100102420 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Creature::Creature() */

Creature * __thiscall Creature::Creature(Creature *this)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)Unit::Unit((Unit *)this,0x40a);
  *puVar2 = &PTR__Creature_100e76848;
  puVar2[4] = &PTR__Creature_100e76bb0;
  *(undefined4 *)(puVar2 + 0xc6) = 0;
  *(undefined8 *)((long)puVar2 + 0x634) = 0x3f8000003f800000;
  *(undefined8 *)((long)puVar2 + 0x63c) = 0;
  *(undefined8 *)((long)puVar2 + 0x64c) = 0;
  *(undefined8 *)((long)puVar2 + 0x644) = 0;
  *(undefined1 *)((long)puVar2 + 0x654) = 0;
  puVar2[0xcb] = 0;
  puVar2[0xcd] = 0;
  puVar2[0xcc] = 0;
  *(undefined2 *)(puVar2 + 0xce) = 0;
  uVar1 = _DAT_100d0fe30;
  *(undefined8 *)((long)puVar2 + 0x67c) = _UNK_100d0fe38;
  *(undefined8 *)((long)puVar2 + 0x674) = uVar1;
  *(undefined8 *)((long)puVar2 + 0x684) = 0xffffffff00000000;
  *(undefined8 *)((long)puVar2 + 0x694) = 0;
  *(undefined8 *)((long)puVar2 + 0x68c) = 0;
  CreatureAppearance::CreatureAppearance((CreatureAppearance *)(puVar2 + 0xd4));
  *(undefined4 *)(this + 0x6d8) = 0;
  *(undefined8 *)(this + 0x6d0) = 0;
  *(undefined8 *)(this + 0x6c8) = 0;
  *(undefined8 *)(this + 0x6c0) = 0;
  this[0x6dd] = (Creature)0x1;
  this[0x6e8] = (Creature)0x0;
  *(undefined8 *)(this + 0x6f0) = 0;
  *(undefined **)(this + 0x6f8) = PTR___mh_execute_header_100d09268;
  *(undefined4 *)(this + 0x700) = 0;
  *(undefined8 *)(this + 0x710) = 0;
  *(undefined8 *)(this + 0x720) = 0;
  *(undefined8 *)(this + 0x718) = 0;
  *(undefined8 *)(this + 0x738) = 0;
  *(undefined8 *)(this + 0x730) = 0;
  *(Creature **)(this + 0x728) = this + 0x730;
  *(undefined4 *)(this + 0x708) = 0;
  this[0x740] = (Creature)0x1;
  *(undefined8 *)(this + 0x758) = 0;
  *(undefined8 *)(this + 0x750) = 0;
  *(undefined8 *)(this + 0x748) = 0;
  CreaturePrototype::CreaturePrototype((CreaturePrototype *)(this + 0x760));
  *(undefined4 *)(this + 0x34) = 9;
  this[0x54] = (Creature)0x1;
  *(undefined4 *)(this + 0x6e4) = 0;
  *(undefined4 *)(this + 0x334) = 0;
  *(undefined4 *)(this + 0x348) = 0;
  std::string::assign((char *)(this + 0x358));
  *(undefined4 *)(this + 0x34c) = 0;
  std::string::assign((char *)(this + 0x370));
  *(undefined4 *)(this + 0x350) = 0;
  std::string::assign((char *)(this + 0x388));
  *(undefined4 *)(this + 0x354) = 0;
  std::string::assign((char *)(this + 0x3a0));
  return this;
}



