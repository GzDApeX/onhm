// ==== CastSpell @ 10014f7cc ====

/* Unit::CastSpell(unsigned int, SpellCastTarget*) */

uint Unit::CastSpell(uint param_1,SpellCastTarget *param_2)

{
  return param_1;
}



// ==== SpellPrototype @ 100bbfd24 ====

/* SpellPrototype::SpellPrototype() */

SpellPrototype * __thiscall SpellPrototype::SpellPrototype(SpellPrototype *this)

{
  byte bVar1;
  uint uVar2;
  ulong uVar3;
  long lVar4;
  
  lVar4 = 0;
  uVar2 = 0;
  *(undefined8 *)(this + 0x10) = 0;
  *(undefined8 *)(this + 0x18) = 0;
  *(undefined8 *)(this + 0x20) = 0;
  *(undefined8 *)(this + 0x40) = 0;
  *(undefined8 *)(this + 0x48) = 0;
  *(undefined8 *)(this + 0x50) = 0;
  do {
    bVar1 = "uuusuuuuuusuiuuuuuffffuuuuuuuuuuuuuuuuufuuuuuuuuuuuuuuuu"[lVar4];
    if (bVar1 < 0x69) {
      if (bVar1 < 0x66) {
        if (bVar1 == 0x62) goto LAB_100bbfe34;
        if (bVar1 == 99) {
          this[uVar2] = (SpellPrototype)0x0;
          uVar2 = uVar2 + 1;
        }
      }
      else {
        if (bVar1 == 0x66) goto LAB_100bbfd7c;
        if (bVar1 == 0x68) {
          uVar3 = (ulong)(uVar2 + 1) & 0xfffffffe;
          *(undefined2 *)(this + uVar3) = 0;
          uVar2 = (int)uVar3 + 2;
        }
      }
    }
    else if (bVar1 < 0x6c) {
      if ((bVar1 == 0x69) || (bVar1 == 0x6b)) {
LAB_100bbfd7c:
        uVar3 = (ulong)(uVar2 + 3) & 0xfffffffc;
        *(undefined4 *)(this + uVar3) = 0;
        uVar2 = (int)uVar3 + 4;
      }
    }
    else if (bVar1 == 0x6c) {
LAB_100bbfe34:
      uVar3 = (ulong)(uVar2 + 7) & 0xfffffff8;
      *(undefined8 *)(this + uVar3) = 0;
      uVar2 = (int)uVar3 + 8;
    }
    else if (bVar1 == 0x73) {
      uVar2 = uVar2 + 7 & 0xfffffff8;
      std::string::assign((char *)(this + uVar2));
      uVar2 = uVar2 + 0x18;
    }
    else if (bVar1 == 0x75) goto LAB_100bbfd7c;
    lVar4 = lVar4 + 1;
    if (lVar4 == 0x38) {
      *(undefined8 *)(this + 0x140) = 0;
      *(undefined8 *)(this + 0x128) = 0;
      *(undefined8 *)(this + 0x120) = 0;
      *(undefined8 *)(this + 0x138) = 0;
      *(undefined8 *)(this + 0x130) = 0;
      *(undefined8 *)(this + 0x118) = 0;
      *(undefined8 *)(this + 0x110) = 0;
      return this;
    }
  } while( true );
}



