// ==== StaticObject @ 10014549c ====

/* StaticObject::StaticObject() */

void __thiscall StaticObject::StaticObject(StaticObject *this)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)Unit::Unit((Unit *)this,0x12);
  *puVar1 = &PTR__StaticObject_100e79040;
  puVar1[4] = &PTR__StaticObject_100e793b0;
  *(undefined1 *)(puVar1 + 199) = 1;
  *(undefined4 *)((long)puVar1 + 0x63c) = 0xffffffff;
  puVar1[200] = 0xffffffff;
  *(undefined2 *)(puVar1 + 0xc9) = 0x100;
  *(undefined8 *)((long)puVar1 + 0x64c) = 0;
  puVar1[0xcd] = 0;
  puVar1[0xcc] = 0;
  *(undefined4 *)(puVar1 + 0xce) = 0;
  *(undefined8 *)((long)puVar1 + 0x674) = 1;
  *(undefined1 *)((long)puVar1 + 0x67c) = 1;
  puVar1[0xd0] = DAT_100d10e58;
  *(undefined4 *)(puVar1 + 0xd1) = 0;
  *(undefined4 *)((long)puVar1 + 0x34) = 0xc;
  *(undefined4 *)(puVar1 + 0xcb) = 0;
  *(undefined1 *)((long)puVar1 + 0x54) = 1;
  *(undefined4 *)(puVar1[3] + 4) = 1;
  return;
}
