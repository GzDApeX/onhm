import unittest

from ocserver.protocol import messages as msg
from ocserver.protocol.framing import C2SEncoder, FrameDecoder, encode_s2c
from ocserver.protocol.opcodes import C2S, S2C
from ocserver.protocol.packet import PacketReader, PacketWriter


def sample_logon(account="tester") -> msg.Logon:
    return msg.Logon(account, "tok", 0x79, "m" * 32, "c" * 32, "", "1.0", 0, 0, 0, 0,
                     0x11111111, 2, 0x22222222, 6, "idfa", "idfv")


class PacketTests(unittest.TestCase):
    def test_roundtrip(self):
        data = PacketWriter().u8(1).u16(2).u32(3).u64(4).f32(1.5).str16("héllo").bytes()
        r = PacketReader(data)
        self.assertEqual((r.u8(), r.u16(), r.u32(), r.u64(), r.f32(), r.str16()),
                         (1, 2, 3, 4, 1.5, "héllo"))
        self.assertEqual(r.remaining(), 0)

    def test_short_read_raises(self):
        with self.assertRaises(EOFError):
            PacketReader(b"\x01").u32()


class FramingTests(unittest.TestCase):
    def test_s2c_header(self):
        self.assertEqual(encode_s2c(0x0005, b"\xaa\xbb"), bytes.fromhex("0800 0500 0000 aabb"))

    def test_c2s_check_sequence(self):
        enc = C2SEncoder(key_digit=3)
        first = enc.encode(0x0018)
        second = enc.encode(0x0004, b"x")
        # check = (prev + (opcode >> 1) + 8*digit) & 0xff
        self.assertEqual(first[4], (0 + 0x0C + 24) & 0xFF)
        self.assertEqual(second[4], (first[4] + 2 + 24) & 0xFF)

    def test_decoder_handles_split_and_coalesced_frames(self):
        enc = C2SEncoder()
        stream = enc.encode(0x15, b"\x01\x00\x00\x00") + enc.encode(0x18)
        dec = FrameDecoder()
        self.assertEqual(dec.feed(stream[:3]), [])
        frames = dec.feed(stream[3:])
        self.assertEqual([f[0] for f in frames], [0x15, 0x18])
        self.assertEqual(frames[0][2], b"\x01\x00\x00\x00")

    def test_decoder_rejects_bad_length(self):
        with self.assertRaises(ValueError):
            FrameDecoder().feed(bytes.fromhex("0200 0400 0000"))


class MessageTests(unittest.TestCase):
    def test_logon_roundtrip(self):
        logon = sample_logon()
        self.assertEqual(msg.Logon.parse(logon.build()), logon)

    def test_login_resp_success_has_level(self):
        r = PacketReader(msg.build_login_resp(msg.GERR_OK, 7))
        self.assertEqual((r.u32(), r.u32()), (0x4001, 7))

    def test_opcode_tables_have_login_flow(self):
        self.assertEqual(S2C[0x0005], "LoginResp")
        self.assertEqual(S2C[0x004C], "CharacterListResp")
        self.assertIn("SendLogon", C2S[0x0004])
        self.assertIn("SendReqListCharacter", C2S[0x004B])


if __name__ == "__main__":
    unittest.main()
