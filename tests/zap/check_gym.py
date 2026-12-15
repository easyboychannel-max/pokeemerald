"""Verifica degli interni tecnici della palestra, eseguibile dalla radice del progetto."""
import json
from pathlib import Path
import struct
import unittest


def read_json(path):
    return json.loads(Path(path).read_text(encoding="utf-8"))


class GymTest(unittest.TestCase):
    def test_interiors(self):
        layouts = {l["id"]: l for l in read_json("data/layouts/layouts.json")["layouts"]}
        groups = read_json("data/maps/map_groups.json")
        town = read_json("data/maps/DewfordTown/map.json")
        for room, size in (("Reception", (12, 10)), ("Elevator", (5, 6)), ("Arena", (18, 12))):
            name = "VelmoraGym" + room
            with self.subTest(room=name):
                self.assertEqual(sum(group.count(name) for group in groups.values()), 1)
                folder = Path("data/maps") / name
                data = read_json(folder / "map.json")
                self.assertEqual(data["name"], name)
                self.assertIn(name + "_MapScripts::", (folder / "scripts.inc").read_text())
                self.assertIn(str(folder / "scripts.inc"), Path("data/event_scripts.s").read_text())
                layout = layouts[data["layout"]]
                w, h = size
                self.assertEqual((layout["width"], layout["height"]), size)
                self.assertEqual(len(Path(layout["border_filepath"]).read_bytes()), 8)
                tiles = struct.unpack(f"<{w*h}H", Path(layout["blockdata_filepath"]).read_bytes())
                # Una via libera dal centro del locale all'uscita provvisoria.
                door = data["warp_events"][0]
                self.assertEqual((door["x"], door["y"]), (w // 2, h - 1))
                for y in range(h // 2, h):
                    self.assertEqual(tiles[y*w + w//2] & 0xC00, 0)
                destination = {"Reception": "DewfordTown", "Elevator": "VelmoraGymReception", "Arena": "VelmoraGymElevator"}[room]
                target_map = read_json(f"data/maps/{destination}/map.json")
                self.assertEqual(door["dest_map"], target_map["id"])
                target = target_map["warp_events"][int(door["dest_warp_id"])]
                if room == "Reception":
                    self.assertEqual((target["x"], target["y"]), (8, 17))
                    self.assertEqual(target["dest_map"], data["id"])
                else:
                    npc = target_map["object_events"][0]
                    self.assertEqual((target["x"], target["y"]), (npc["x"], npc["y"] + 1))



if __name__ == "__main__":
    unittest.main()
