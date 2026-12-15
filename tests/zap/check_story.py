"""Contract checks for the Alpha maps, teams and script state."""
from pathlib import Path
import json
import re
import struct
import unittest


def read(name):
    return json.loads(Path(name).read_text())


class StoryTests(unittest.TestCase):
    def test_parties(self):
        src = Path("src/data/trainer_parties.h").read_text()
        expected = [[("5", "TREECKO"), ("5", "INKAY")],
                    [("6", "FLABEBE"), ("7", "BEEDRILL")],
                    [("14", "HIPPOWDON"), ("16", "GARCHOMP")]]
        for num, team in enumerate(expected):
            body = src.split(f"sZapTeam{num}[] = {{")[1].split("};")[0]
            self.assertEqual(re.findall(r"lvl = (\d+), .species = SPECIES_(\w+)", body), team)

    def test_rescue_experience(self):
        commands = Path("src/battle_script_commands.c").read_text()
        exp = commands.split("static void Cmd_getexp(void)\n{")[1].split("\n}")[0]
        self.assertNotIn("VAR_UNUSED_0x404E", exp)
        self.assertIn("FlagGet(FLAG_UNUSED_0x020)", exp)
        self.assertIn("gSentPokesToOpponent", exp)

    def test_rescue(self):
        story = Path("data/scripts/zap.inc").read_text()
        self.assertEqual(story.count("special ZapAlly"), 1)
        for phase in ["First", "Second"]:
            retry = story.split(f"Zap_Retry{phase}:")[1].split("end\n")[0]
            self.assertIn("goto Zap_" + phase, retry)
        self.assertLess(story.index("goto_if_ne VAR_RESULT, 1, Zap_RetrySecond"),
                        story.index("setflag FLAG_UNUSED_0x020"))
        self.assertEqual(story.count("setflag FLAG_UNUSED_0x020"), 1)

    def test_type_table(self):
        src = Path("src/battle_main.c").read_text()
        table = src.split("const u8 gTypeEffectiveness[")[1].split("};")[0]
        size = int(table.split("]")[0])
        entries = [x.strip() for x in table.split("{")[1].split(",") if x.strip()]
        self.assertEqual(len(entries), size)
        self.assertEqual(entries[-3], "TYPE_ENDTABLE")

    def test_access(self):
        for name in ("ZapRoute1", "ZapRoute2", "VelmoraWoods", "VelmoraVolcano"):
            data = read(f"data/maps/{name}/map.json")
            layout = next(l for l in read("data/layouts/layouts.json")["layouts"] if l["id"] == data["layout"])
            w,h = layout["width"],layout["height"]
            tiles = struct.unpack(f"<{w*h}H", Path(layout["blockdata_filepath"]).read_bytes())
            occupied = {(obj["x"], obj["y"]) for obj in data["object_events"]}
            todo, seen = [(12, 14)], set()
            while todo:
                x,y = todo.pop()
                if not (0 <= x < w and 0 <= y < h) or (x,y) in seen or (x,y) in occupied or tiles[y*w+x] & 0xC00:
                    continue
                seen.add((x,y))
                todo.extend([(x-1,y),(x+1,y),(x,y-1),(x,y+1)])
            for event in data["coord_events"]:
                self.assertIn((event["x"],event["y"]),seen)
            self.assertTrue(any(tiles[y*w+x] == 0x300D for x,y in seen))
            wild = read("src/data/wild_encounters.json")["wild_encounter_groups"][0]["encounters"]
            self.assertEqual(len(next(g for g in wild if g["map"] == data["id"])["land_mons"]["mons"]),12)


if __name__ == "__main__":
    unittest.main()
