// ==== Satisfication @ 100bbcb28 ====

/* Achievement::Satisfication(int, int, int const*) */

bool __thiscall Achievement::Satisfication(Achievement *this,int param_1,int param_2,int *param_3)

{
  if (((*(int *)(this + (long)param_1 * 4 + 0x1c) == param_2) &&
      (*(int *)(this + (long)param_1 * 0xc + 0x44) == 0 ||
       *(int *)(this + (long)param_1 * 0xc + 0x44) == *param_3)) &&
     (*(int *)(this + (long)param_1 * 0xc + 0x48) == 0 ||
      *(int *)(this + (long)param_1 * 0xc + 0x48) == param_3[1])) {
    return *(int *)(this + (long)param_1 * 0xc + 0x4c) == 0 ||
           *(int *)(this + (long)param_1 * 0xc + 0x4c) == param_3[2];
  }
  return false;
}
