// ==== TransSelDunIndexToTypeMap @ 100392518 ====

/* CRandDungeonDlg::TransSelDunIndexToTypeMap() */

void __thiscall CRandDungeonDlg::TransSelDunIndexToTypeMap(CRandDungeonDlg *this)

{
  int iVar1;
  
  iVar1 = *(int *)(this + 0x1c8);
  if (((-1 < iVar1) && (iVar1 < (int)((ulong)(DAT_100fd7a40 - DAT_100fd7a38) >> 5) / 2)) &&
     ((*(uint *)(this + 0x1cc) & 0xfffffffe) == 2)) {
    *(uint *)(this + 0x1d0) = (uint)(*(uint *)(this + 0x1cc) != 2) | iVar1 << 1;
  }
  return;
}
