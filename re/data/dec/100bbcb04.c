// ==== Achievement @ 100bbcb04 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Achievement::Achievement() */

Achievement * __thiscall Achievement::Achievement(Achievement *this)

{
  byte bVar1;
  undefined8 uVar2;
  uint uVar3;
  ulong uVar4;
  long lVar5;
  
  lVar5 = 0;
  uVar3 = 0;
  *(undefined8 *)(this + 0x150) = 0;
  *(undefined8 *)(this + 0x158) = 0;
  *(undefined8 *)(this + 0x160) = 0;
  do {
    bVar1 = "uiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiuuuuuuuuuuuiiuuuuuuuuuuuuuusu"
            [lVar5];
    if (bVar1 < 0x69) {
      if (bVar1 < 0x66) {
        if (bVar1 == 0x62) goto LAB_100bbca00;
        if (bVar1 == 99) {
          this[uVar3] = (Achievement)0x0;
          uVar3 = uVar3 + 1;
        }
      }
      else {
        if (bVar1 == 0x66) goto LAB_100bbc948;
        if (bVar1 == 0x68) {
          uVar4 = (ulong)(uVar3 + 1) & 0xfffffffe;
          *(undefined2 *)(this + uVar4) = 0;
          uVar3 = (int)uVar4 + 2;
        }
      }
    }
    else if (bVar1 < 0x6c) {
      if ((bVar1 == 0x69) || (bVar1 == 0x6b)) {
LAB_100bbc948:
        uVar4 = (ulong)(uVar3 + 3) & 0xfffffffc;
        *(undefined4 *)(this + uVar4) = 0;
        uVar3 = (int)uVar4 + 4;
      }
    }
    else if (bVar1 == 0x6c) {
LAB_100bbca00:
      uVar4 = (ulong)(uVar3 + 7) & 0xfffffff8;
      *(undefined8 *)(this + uVar4) = 0;
      uVar3 = (int)uVar4 + 8;
    }
    else if (bVar1 == 0x73) {
      uVar3 = uVar3 + 7 & 0xfffffff8;
      std::string::assign((char *)(this + uVar3));
      uVar3 = uVar3 + 0x18;
    }
    else if (bVar1 == 0x75) goto LAB_100bbc948;
    lVar5 = lVar5 + 1;
    if (lVar5 == 0x56) {
      *(undefined8 *)(this + 0xc) = 0xffffffffffffffff;
      *(undefined8 *)(this + 4) = 0xffffffffffffffff;
      *(undefined4 *)(this + 0x14) = 0xffffffff;
      *(undefined8 *)(this + 0x44) = 0;
      *(undefined4 *)(this + 0x4c) = 0;
      *(undefined8 *)(this + 0x50) = 0;
      *(undefined4 *)(this + 0x58) = 0;
      uVar2 = _DAT_100d2d5b0;
      *(undefined8 *)(this + 0x20) = _UNK_100d2d5b8;
      *(undefined8 *)(this + 0x18) = uVar2;
      *(undefined8 *)(this + 0x5c) = 0;
      *(undefined4 *)(this + 100) = 0;
      *(undefined8 *)(this + 0x68) = 0;
      *(undefined4 *)(this + 0x70) = 0;
      *(undefined8 *)(this + 0xc4) = 0x100000001;
      *(undefined8 *)(this + 0xbc) = 0x100000001;
      *(undefined4 *)(this + 0x7c) = 0;
      *(undefined8 *)(this + 0x74) = 0;
      *(undefined4 *)(this + 0x88) = 0;
      *(undefined8 *)(this + 0x80) = 0;
      *(undefined8 *)(this + 0xf4) = 0;
      *(undefined8 *)(this + 0xec) = 0;
      *(undefined8 *)(this + 0x30) = 0;
      *(undefined8 *)(this + 0x28) = 0;
      *(undefined8 *)(this + 0x8c) = 0;
      *(undefined4 *)(this + 0x94) = 0;
      *(undefined8 *)(this + 0x98) = 0;
      *(undefined4 *)(this + 0xa0) = 0;
      *(undefined8 *)(this + 0xd4) = 0x100000001;
      *(undefined8 *)(this + 0xcc) = 0x100000001;
      *(undefined8 *)(this + 0x174) = 0;
      *(undefined8 *)(this + 0x16c) = 0;
      *(undefined8 *)(this + 0x184) = 0;
      *(undefined8 *)(this + 0x17c) = 0;
      *(undefined8 *)(this + 0x38) = 0;
      *(undefined8 *)(this + 0xa4) = 0;
      *(undefined4 *)(this + 0xac) = 0;
      *(undefined8 *)(this + 0x18c) = 0;
      *(undefined4 *)(this + 0x40) = 0;
      *(undefined8 *)(this + 0xb0) = 0;
      *(undefined4 *)(this + 0xb8) = 0;
      uVar2 = _DAT_100d17090;
      *(undefined8 *)(this + 0xe4) = _UNK_100d17098;
      *(undefined8 *)(this + 0xdc) = uVar2;
      *(undefined8 *)(this + 0x104) = 0;
      *(undefined8 *)(this + 0xfc) = 0;
      *(undefined4 *)(this + 0x10c) = 0;
      this[0x194] = (Achievement)0x0;
      *(undefined8 *)(this + 0x110) = DAT_100d10448;
      return this;
    }
  } while( true );
}
