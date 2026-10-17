// ==== Load @ 1003d3394 ====

/* CStringPack::Load(glitch::io::IReadFile&, int) */

undefined8 __thiscall CStringPack::Load(CStringPack *this,IReadFile *param_1,int param_2)

{
  int iVar1;
  void *pvVar2;
  int *piVar3;
  
  iVar1 = param_2 << 1;
  if (0x7fffffff < (uint)param_2) {
    iVar1 = -1;
  }
  pvVar2 = operator_new__((long)iVar1);
  *(void **)(this + 8) = pvVar2;
  piVar3 = (int *)((long)pvVar2 + 3U & 0xfffffffffffffffc);
  (**(code **)(*(long *)param_1 + 0x18))(param_1,piVar3,param_2);
  iVar1 = *piVar3;
  *(int *)(this + 0x10) = iVar1;
  *(int **)(this + 0x18) = piVar3 + 1;
  *(int **)(this + 0x20) = piVar3 + 1 + iVar1;
  return 1;
}



// ==== GetString @ 1003d340c ====

/* CStringPack::GetString(int) const */

char * __thiscall CStringPack::GetString(CStringPack *this,int param_1)

{
  if (*(long *)(this + 0x20) == 0) {
    return "!!NOT LOADED!!";
  }
  if (param_1 < *(int *)(this + 0x10)) {
    return (char *)(*(long *)(this + 0x20) +
                   (ulong)*(uint *)(*(long *)(this + 0x18) + (long)param_1 * 4));
  }
  return "!!id_too_large!!";
}



