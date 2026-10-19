// ==== StaticObjectPrototype @ 100bc0888 ====

/* StaticObjectPrototype::StaticObjectPrototype() */

StaticObjectPrototype * __thiscall
StaticObjectPrototype::StaticObjectPrototype(StaticObjectPrototype *this)

{
  byte bVar1;
  uint uVar2;
  ulong uVar3;
  long lVar4;
  
  lVar4 = 0;
  uVar2 = 0;
  do {
    bVar1 = "uuuuuuufuuuuuuuuuuuu"[lVar4];
    if (bVar1 < 0x69) {
      if (bVar1 < 0x66) {
        if (bVar1 == 0x62) goto LAB_100bc097c;
        if (bVar1 == 99) {
          this[uVar2] = (StaticObjectPrototype)0x0;
          uVar2 = uVar2 + 1;
        }
      }
      else {
        if (bVar1 == 0x66) goto LAB_100bc08c4;
        if (bVar1 == 0x68) {
          uVar3 = (ulong)(uVar2 + 1) & 0xfffffffe;
          *(undefined2 *)(this + uVar3) = 0;
          uVar2 = (int)uVar3 + 2;
        }
      }
    }
    else if (bVar1 < 0x6c) {
      if ((bVar1 == 0x69) || (bVar1 == 0x6b)) {
LAB_100bc08c4:
        uVar3 = (ulong)(uVar2 + 3) & 0xfffffffc;
        *(undefined4 *)(this + uVar3) = 0;
        uVar2 = (int)uVar3 + 4;
      }
    }
    else if (bVar1 == 0x6c) {
LAB_100bc097c:
      uVar3 = (ulong)(uVar2 + 7) & 0xfffffff8;
      *(undefined8 *)(this + uVar3) = 0;
      uVar2 = (int)uVar3 + 8;
    }
    else if (bVar1 == 0x73) {
      uVar2 = uVar2 + 7 & 0xfffffff8;
      std::string::assign((char *)(this + uVar2));
      uVar2 = uVar2 + 0x18;
    }
    else if (bVar1 == 0x75) goto LAB_100bc08c4;
    lVar4 = lVar4 + 1;
    if (lVar4 == 0x14) {
      return this;
    }
  } while( true );
}
