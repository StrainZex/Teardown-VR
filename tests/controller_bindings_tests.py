"""Check packaged SteamVR action schema, input types and complete default reachability."""
from pathlib import Path
import json
ROOT=Path(__file__).resolve().parents[1]
folder=ROOT/'package/input'
manifest=json.loads((folder/'actions.json').read_text())
actions={a['name']:a['type'] for a in manifest['actions']}
assert len(actions)==14
assert {b['controller_type'] for b in manifest['default_bindings']}=={'oculus_touch','knuckles','vive_controller'}
for item in manifest['default_bindings']:
 path=Path(item['binding_url']);assert not path.is_absolute() and '..' not in path.parts
 binding=json.loads((folder/path).read_text());assert binding['controller_type']==item['controller_type']
 outputs=set()
 for source in binding['bindings']['/actions/teardown']['sources']:
  assert '/input/system' not in source['path'], 'System buttons must remain reserved for SteamVR'
  for input_name,entry in source['inputs'].items():
   output=entry['output'];assert output in actions
   assert actions[output]=={'position':'vector2','pull':'vector1','click':'boolean'}[input_name]
   outputs.add(output)
 for hand in ['left','right']:
  required=['axis','trigger','grip','secondary']+(['pad_click'] if item['controller_type']=='vive_controller' else ['primary','axis_click'])
  assert all(f'/actions/teardown/in/{hand}_{name}' in outputs for name in required)
 if item['controller_type']=='oculus_touch':
  assert any(s['path']=='/user/hand/left/input/x' for s in binding['bindings']['/actions/teardown']['sources'])
 if item['controller_type']=='knuckles':
  assert all(s['parameters']['force_input']=='force' for s in binding['bindings']['/actions/teardown']['sources'] if s['path'].endswith('/grip'))
for variant in ['current','compat/26320217','compat/legacy21']:
 for name in ['renderer_bridge.cpp','controller_bridge.h','vr_menu.h','game_pointer.h']:
  text=(ROOT/'src'/variant/name).read_text()
  assert 'systemVR->GetControllerState' not in text, f'Unnormalized consumer: {variant}/{name}'
 text=(ROOT/'src'/variant/'renderer_bridge.cpp').read_text()
 assert 'ActionControllers::Init(self,systemVR,Log)' in text
 assert 'ActionControllers::Update(systemVR,frames)' in text
print('Controller bindings and all runtime integrations passed')
