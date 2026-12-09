# src/*/*.ino icindeki FW_VER ve "GUNCELLEME NOTU" satirindan fw/manifest.json uretir.
# Anahtar = klasor adi = cihazin kendi adi (panel, kumanda, kumandac6); uygulama cihazin adina gore secer.
# 9 Aralik: bir yazilim DERLENEMEZSE onun satiri ESKI haliyle kalir (eskiden surum numarasi yine de artiyordu,
# uygulama "yeni surum var" deyip cihaza eski dosyayi yukluyordu: kumanda v45 olayi).
import re, json, os
old = {}
try:
    old = json.load(open('fw/manifest.json', encoding='utf-8'))
except Exception:
    pass
m = {}
for d in ['panel', 'kumanda', 'kumandac6']:
    p = f'src/{d}/{d}.ino'
    if not os.path.exists(p):
        continue
    if not os.path.exists(f'build/{d}/{d}.ino.bin'):
        if d in old:
            m[d] = old[d]
        print(f'{d}: DERLENEMEDI, eski satir korunuyor')
        continue
    s = open(p, encoding='utf-8', errors='ignore').read()
    v = int(re.search(r'const\s+int\s+FW_VER\s*=\s*(\d+)', s).group(1))
    n = re.search(r'//\s*GUNCELLEME NOTU:\s*(.*)', s)
    m[d] = {'ver': v, 'file': f'fw/{d}.bin', 'note': n.group(1).strip() if n else ''}
os.makedirs('fw', exist_ok=True)
json.dump(m, open('fw/manifest.json', 'w', encoding='utf-8'), ensure_ascii=False, indent=1)
print(m)
