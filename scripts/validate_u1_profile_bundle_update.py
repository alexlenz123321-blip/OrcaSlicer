import json, pathlib, sys
from collections import Counter
root=pathlib.Path(sys.argv[1])
old=pathlib.Path(sys.argv[2])
def unique(pairs):
    out={}
    for k,v in pairs:
        assert k not in out, f"duplicate JSON key {k}"
        out[k]=v
    return out
def load(path): return json.loads(path.read_text(encoding="utf-8-sig"), object_pairs_hook=unique)
def manifest(base):
    m=load(base/"Snapmaker.json")
    groups={}
    for section in ("filament_list","machine_list","process_list","machine_model_list"):
        data={}
        for record in m[section]:
            profile=load(base/"Snapmaker"/record["sub_path"])
            assert record["name"]==profile["name"], record
            assert record["name"] not in data, record
            data[record["name"]]=profile
        groups[section]=data
    return m,groups
bm,b=manifest(old); nm,n=manifest(root)
assert bm["version"]=="02.03.09.00"; assert nm["version"]=="02.03.13.00"
for section in b:
    assert b[section].keys() <= n[section].keys(), (section,b[section].keys()-n[section].keys())
fil=n["filament_list"]
new_groups=["Generic EVA","Generic HIPS","Generic PE","Generic PE-CF","Generic PHA","Generic TPU 90A","Snapmaker PAHT-CF","Snapmaker PLA Aero"]
for group in new_groups:
    for size in ["0.4","0.6","0.8"]:
        key=f"{group} @U1 {size} nozzle"; v=fil[key]
        assert key not in b["filament_list"]
        assert v["instantiation"]=="true"
        assert v["compatible_printers"]==[f"Snapmaker U1 ({size} nozzle)"]
        seen={key}; inherited=v
        while inherited.get("inherits"):
            parent=inherited["inherits"]; assert parent not in seen and parent in fil, (key,parent)
            seen.add(parent); inherited=fil[parent]
        assert f"{group} @U1 base" in seen
for size in ["0.2","0.4","0.6","0.8"]:
    key=f"Snapmaker U1 ({size} nozzle)"
    a=b["machine_list"][key]; z=n["machine_list"][key]
    assert set(a)==set(z)
    assert {k for k in a if a[k]!=z[k]}=={"printer_settings_id","change_filament_gcode","machine_end_gcode"}
    assert z["printer_settings_id"]==f"Snapmaker U1 {size} nozzle"
for name,v in n["filament_list"].items():
    if name not in b["filament_list"] and v.get("instantiation")=="true":
        assert v["compatible_printers"],name
for name in b["filament_list"]:
    if "@U1" not in name: continue
    for field in ("name","filament_id","inherits","compatible_printers","filament_vendor","filament_type"):
        assert b["filament_list"][name].get(field)==n["filament_list"][name].get(field),(name,field)
print("PASS: bundle manifest names, no removed presets, 24 new instantiations and inheritance, retained U1 identity, machine changes constrained")
print("counts:",[(g,len(b[g]),len(n[g])) for g in n])
