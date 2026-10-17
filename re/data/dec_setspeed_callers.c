// refs to 0x100124094:
//   from Entry Point  (no fn)
//   from 10118d4e5  (no fn)
//   from 100e764f8  (no fn)
//   from 100e768a0  (no fn)
//   from 100e76ef8  (no fn)
//   from 100e77120  (no fn)
//   from 100e778b0  (no fn)
//   from 100e77c00  (no fn)
//   from 100e79098  (no fn)
//   from 100e79550  (no fn)
//   from 1000f8b7c  in MissileEffect @ 1000f8af0
//   from 1000f8aa0  in MissileEffect @ 1000f8a14

// ==== MissileEffect @ 1000f8af0 ====

/* MissileEffect::MissileEffect(unsigned long long, unsigned long long, int, float,
   glitch::core::vector3d<float>, unsigned int, int) */

MissileEffect * __thiscall
MissileEffect::MissileEffect
          (float param_4,MissileEffect *this,undefined8 param_1,undefined8 param_2,
          undefined4 param_3,undefined8 param_6,undefined4 param_7,undefined4 param_8)

{
  LocatableObject *this_00;
  
  this_00 = (LocatableObject *)LocatableObject::LocatableObject((LocatableObject *)this,0x200a);
  *(undefined ***)this_00 = &PTR__MissileEffect_100e764a0;
  *(undefined ***)(this_00 + 0x20) = &PTR__MissileEffect_100e76578;
  *(undefined4 *)(this_00 + 0x210) = 0xffffffff;
  *(undefined8 *)(this_00 + 0x218) = param_1;
  *(undefined8 *)(this_00 + 0x220) = param_2;
  *(undefined4 *)(this_00 + 0x228) = param_3;
  *(undefined4 *)(this_00 + 0x22c) = param_7;
  this_00[0x230] = (LocatableObject)0x0;
  *(undefined4 *)(this_00 + 0x234) = 0xffffffff;
  *(undefined4 *)(this_00 + 0x238) = param_8;
  *(undefined4 *)(this_00 + 0x23c) = 0;
  *(undefined8 *)(this_00 + 0x240) = 0;
  LocatableObject::SetSpeed(this_00,param_4);
  (**(code **)(*(long *)this + 0x68))(this,param_6);
  *(undefined4 *)(this + 0x254) = 0;
  return this;
}



// ==== MissileEffect @ 1000f8a14 ====

/* MissileEffect::MissileEffect(unsigned long long, unsigned long long, int, float,
   glitch::core::vector3d<float>, unsigned int, int) */

MissileEffect * __thiscall
MissileEffect::MissileEffect
          (float param_4,MissileEffect *this,undefined8 param_1,undefined8 param_2,
          undefined4 param_3,undefined8 param_6,undefined4 param_7,undefined4 param_8)

{
  LocatableObject *this_00;
  
  this_00 = (LocatableObject *)LocatableObject::LocatableObject((LocatableObject *)this,0x200a);
  *(undefined ***)this_00 = &PTR__MissileEffect_100e764a0;
  *(undefined ***)(this_00 + 0x20) = &PTR__MissileEffect_100e76578;
  *(undefined4 *)(this_00 + 0x210) = 0xffffffff;
  *(undefined8 *)(this_00 + 0x218) = param_1;
  *(undefined8 *)(this_00 + 0x220) = param_2;
  *(undefined4 *)(this_00 + 0x228) = param_3;
  *(undefined4 *)(this_00 + 0x22c) = param_7;
  this_00[0x230] = (LocatableObject)0x0;
  *(undefined4 *)(this_00 + 0x234) = 0xffffffff;
  *(undefined4 *)(this_00 + 0x238) = param_8;
  *(undefined4 *)(this_00 + 0x23c) = 0;
  *(undefined8 *)(this_00 + 0x240) = 0;
  LocatableObject::SetSpeed(this_00,param_4);
  (**(code **)(*(long *)this + 0x68))(this,param_6);
  *(undefined4 *)(this + 0x254) = 0;
  return this;
}



