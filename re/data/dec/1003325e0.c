// ==== IsItemEmbeding @ 1003325e0 ====

/* CGemEmbed::IsItemEmbeding(int) */

bool __thiscall CGemEmbed::IsItemEmbeding(CGemEmbed *this,int param_1)

{
  if (param_1 == *(int *)(this + 0x1c0)) {
    return true;
  }
  return param_1 == *(int *)(this + 0x1e0);
}
