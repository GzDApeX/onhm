// ==== GetSubTypeString @ 1001c4874 ====

/* AUCTION::CAuctionCategory::GetSubTypeString(unsigned int, unsigned int) */

undefined1  [16] AUCTION::CAuctionCategory::GetSubTypeString(uint param_1,uint param_2)

{
  return ZEXT416(param_2) << 0x40;
}
