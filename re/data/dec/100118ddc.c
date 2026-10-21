// ==== IsOutOfDuelArea @ 100118ddc ====

/* Hero::IsOutOfDuelArea() */

byte __thiscall Hero::IsOutOfDuelArea(Hero *this)

{
  Hero HVar1;
  float fVar2;
  float local_2c;
  float fStack_28;
  float local_24;
  
  (**(code **)(*(long *)this + 0x78))(&local_2c);
  fVar2 = SQRT((*(float *)(this + 0x8644) - fStack_28) * (*(float *)(this + 0x8644) - fStack_28) +
               (*(float *)(this + 0x8640) - local_2c) * (*(float *)(this + 0x8640) - local_2c) +
               (*(float *)(this + 0x8648) - local_24) * (*(float *)(this + 0x8648) - local_24));
  if (fVar2 <= 40.0) {
    HVar1 = this[0x864c];
    if ((38.0 <= fVar2) || (((byte)HVar1 & 1) == 0)) goto LAB_100118e70;
    HVar1 = (Hero)0x0;
  }
  else {
    HVar1 = (Hero)0x1;
  }
  this[0x864c] = HVar1;
  HVar1 = (Hero)(40.0 < fVar2);
LAB_100118e70:
  return (byte)HVar1 & 1;
}
