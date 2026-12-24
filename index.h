<!DOCTYPE html>
<html lang="ru">
<head>
<meta charset="UTF-8">
<title>Minecraft Clone PC v21.0 — Новое меню</title>
<style>
  * { box-sizing: border-box; user-select: none; margin: 0; padding: 0; }
  body { overflow: hidden; background: #87CEEB; font-family: 'Segoe UI', Tahoma, sans-serif; }
  canvas { display: block; width: 100vw; height: 100vh; }

  #hud { position: fixed; inset: 0; pointer-events: none; }
  #top-bar {
    position: absolute; top: 10px; left: 10px; right: 10px;
    display: flex; justify-content: space-between; align-items: flex-start;
    color: #fff; text-shadow: 1px 1px 2px #000; font-size: 13px;
  }
  .panel-info { background: rgba(0,0,0,0.45); padding: 8px 12px; border-radius: 6px; line-height: 1.5; }
  #toast {
    position: absolute; top: 90px; left: 50%; transform: translateX(-50%);
    background: rgba(0,0,0,0.75); color: #ffd700; padding: 8px 16px;
    border-radius: 6px; font-weight: bold; opacity: 0; transition: opacity 0.25s;
  }
  #crosshair { position: absolute; top: 50%; left: 50%; width: 18px; height: 18px; transform: translate(-50%, -50%); }
  #crosshair::before, #crosshair::after { content: ''; position: absolute; background: rgba(255,255,255,0.85); }
  #crosshair::before { left: 8px; top: 0; width: 2px; height: 18px; }
  #crosshair::after { top: 8px; left: 0; width: 18px; height: 2px; }
  #break-bar-wrap { position: absolute; top: calc(50% + 18px); left: 50%; transform: translateX(-50%); width: 90px; height: 8px; background: rgba(0,0,0,0.6); border: 1px solid #fff; display: none; }
  #break-bar { height: 100%; width: 0%; background: #4caf50; }
  #bottom-hud { position: absolute; bottom: 12px; left: 50%; transform: translateX(-50%); display: flex; flex-direction: column; align-items: center; gap: 6px; }
  #stats { display: flex; gap: 16px; background: rgba(0,0,0,0.5); padding: 5px 14px; border-radius: 6px; color: #fff; font-size: 14px; font-weight: bold; }
  #hotbar { display: flex; gap: 4px; background: rgba(0,0,0,0.6); padding: 5px; border-radius: 6px; }
  .slot { width: 50px; height: 50px; border: 2px solid #555; background: rgba(255,255,255,0.1); position: relative; display: flex; align-items: center; justify-content: center; cursor: pointer; pointer-events: auto; }
  .slot.active { border-color: #ffd700; background: rgba(255,215,0,0.2); transform: scale(1.06); }
  .slot canvas, .slot img { width: 34px; height: 34px; image-rendering: pixelated; }
  .slot .count { position: absolute; bottom: 2px; right: 4px; color: #fff; font-size: 12px; font-weight: bold; text-shadow: 1px 1px 1px #000; }
  .slot .key-hint { position: absolute; top: 2px; left: 4px; color: #ccc; font-size: 10px; }
  #held-name { color: #fff; text-shadow: 1px 1px 2px #000; font-size: 13px; height: 18px; }

  .overlay { position: fixed; inset: 0; background: rgba(0,0,0,0.7); display: flex; align-items: center; justify-content: center; z-index: 10; }

  /* ---------- НОВОЕ МЕНЮ ---------- */
  #pause-screen {
    flex-direction: column; text-align: center;
    background: radial-gradient(circle at 50% 25%, #1e3a2b 0%, #0d1a12 55%, #050a06 100%);
    color: #fff; padding: 20px;
  }
  #menu-card {
    display: flex; flex-direction: column; align-items: center; gap: 18px;
    padding: 34px 44px;
    background: rgba(10, 20, 14, 0.78);
    border: 2px solid #3f6b4a;
    border-radius: 14px;
    box-shadow: 0 0 40px rgba(0, 0, 0, 0.7), inset 0 0 30px rgba(0, 0, 0, 0.5);
    min-width: 440px;
  }
  #menu-title {
    font-size: 54px; font-weight: 900; letter-spacing: 6px;
    color: #fff; text-shadow: 0 4px 0 #1b2a1f, 0 0 30px rgba(126, 255, 155, 0.5);
    margin-bottom: 2px;
  }
  #menu-sub {
    font-size: 13px; color: #a8d5b5; letter-spacing: 1.5px; margin-top: -10px;
  }
  .menu-btn {
    width: 100%; padding: 14px 22px;
    background: linear-gradient(180deg, #4d8a5a 0%, #2f5e3a 100%);
    color: #fff; font-size: 18px; font-weight: 800; letter-spacing: 1.5px;
    border: 2px solid #7ec88e; border-radius: 8px; cursor: pointer;
    box-shadow: 0 4px 0 #1b3a24, 0 6px 14px rgba(0,0,0,0.5);
    transition: transform 0.08s, box-shadow 0.08s, background 0.15s;
    text-transform: uppercase;
  }
  .menu-btn:hover {
    background: linear-gradient(180deg, #5fa56f 0%, #3a7548 100%);
    transform: translateY(-1px);
    box-shadow: 0 5px 0 #1b3a24, 0 8px 18px rgba(0,0,0,0.55);
  }
  .menu-btn:active {
    transform: translateY(2px);
    box-shadow: 0 2px 0 #1b3a24, 0 3px 8px rgba(0,0,0,0.5);
  }
  .menu-btn.small {
    padding: 10px 14px; font-size: 13px; letter-spacing: 1px;
  }
  .menu-row {
    display: flex; gap: 10px; width: 100%;
  }
  .menu-row .menu-btn { flex: 1; }
  #menu-footer {
    font-size: 12px; color: #6a8f75; margin-top: 4px;
  }
  #menu-creative-btn {
    background: linear-gradient(180deg, #8a5a4d 0%, #5e3a2f 100%);
    border-color: #c88e7e;
    box-shadow: 0 4px 0 #3a241b, 0 6px 14px rgba(0,0,0,0.5);
  }
  #menu-creative-btn:hover {
    background: linear-gradient(180deg, #a56f5f 0%, #75483a 100%);
  }
  #menu-creative-btn.active {
    background: linear-gradient(180deg, #c9a24d 0%, #8a6a2f 100%);
    border-color: #ffe08a;
  }

  #craft-modal { display: flex; flex-direction: column; gap: 14px; background: #c6c6c6; border: 4px solid #373737; padding: 18px; border-radius: 6px; color: #222; min-width: 540px; max-width: 90vw; max-height: 90vh; overflow-y: auto; box-shadow: 0 10px 30px rgba(0,0,0,0.8); }
  .modal-header { display: flex; justify-content: space-between; align-items: center; }
  .modal-header h2 { font-size: 18px; }
  .close-btn { background: #d9534f; color: #fff; border: none; padding: 5px 12px; border-radius: 4px; cursor: pointer; font-weight: bold; }
  .craft-area { display: flex; align-items: center; justify-content: center; gap: 20px; background: #8b8b8b; padding: 14px; border: 2px solid #373737; }
  .craft-grid { display: grid; gap: 4px; }
  .grid-2x2 { grid-template-columns: repeat(2, 50px); }
  .grid-3x3 { grid-template-columns: repeat(3, 50px); }
  .inv-grid { display: grid; grid-template-columns: repeat(9, 50px); gap: 4px; justify-content: center; }
  .ui-slot { width: 50px; height: 50px; background: #8b8b8b; border-top: 2px solid #373737; border-left: 2px solid #373737; border-right: 2px solid #fff; border-bottom: 2px solid #fff; position: relative; display: flex; align-items: center; justify-content: center; cursor: pointer; }
  .ui-slot:hover { background: #a0a0a0; }
  .ui-slot img { width: 34px; height: 34px; image-rendering: pixelated; pointer-events: none; }
  .ui-slot .count { position: absolute; bottom: 2px; right: 4px; color: #fff; font-size: 12px; font-weight: bold; text-shadow: 1px 1px 1px #000; pointer-events: none; }
  .arrow { font-size: 28px; font-weight: bold; color: #373737; }
  .recipes-hint { font-size: 12px; background: #dcdcdc; padding: 8px; border-radius: 4px; line-height: 1.45; }

  #creative-panel { display: none; flex-direction: column; gap: 8px; background: #2b2b2b; border: 2px solid #111; padding: 12px; border-radius: 6px; }
  #creative-panel h3 { color: #ffd700; font-size: 14px; letter-spacing: 1px; }
  #creative-grid { display: grid; grid-template-columns: repeat(10, 50px); gap: 4px; justify-content: center; }
  #creative-panel .ui-slot { background: #4a4a4a; border-top: 2px solid #111; border-left: 2px solid #111; border-right: 2px solid #888; border-bottom: 2px solid #888; }
  #creative-panel .ui-slot:hover { background: #5a5a5a; }

  #cursor-item { position: fixed; pointer-events: none; z-index: 999; width: 40px; height: 40px; display: none; transform: translate(-50%, -50%); }
  #cursor-item img { width: 36px; height: 36px; image-rendering: pixelated; }
  #cursor-item .count { position: absolute; bottom: 0; right: 2px; color: #fff; font-size: 13px; font-weight: bold; text-shadow: 1px 1px 2px #000; }

  #armor-panel { display: flex; gap: 8px; align-items: center; background: #8b8b8b; padding: 10px; border: 2px solid #373737; border-radius: 4px; }
  #armor-panel .ui-slot { width: 50px; height: 50px; }
  #armor-panel .armor-label { font-size: 12px; font-weight: bold; color: #333; margin-left: 10px; }

  #trash-panel { display: none; align-items: center; gap: 10px; background: #2b2b2b; border: 2px solid #111; padding: 10px 14px; border-radius: 6px; }
  #trash-panel.visible { display: flex; }
  #trash-panel .trash-label { color: #f87171; font-weight: bold; font-size: 14px; letter-spacing: 1px; }
  #trash-slot { width: 56px; height: 56px; background: #4a1a1a; border: 2px solid #dc2626; border-radius: 4px; display: flex; align-items: center; justify-content: center; cursor: pointer; font-size: 30px; color: #dc2626; transition: background 0.15s, transform 0.1s; }
  #trash-slot:hover { background: #6b1a1a; transform: scale(1.05); }
  #trash-slot.has-item { background: #7f1d1d; color: #fff; }

  #furnace-overlay { display: none; }
  #furnace-modal { display: flex; flex-direction: column; gap: 14px; background: #c6c6c6; border: 4px solid #373737; padding: 18px; border-radius: 6px; color: #222; min-width: 540px; max-width: 90vw; max-height: 90vh; overflow-y: auto; box-shadow: 0 10px 30px rgba(0,0,0,0.8); }
  #furnace-area { display: flex; align-items: center; justify-content: center; gap: 20px; background: #8b8b8b; padding: 18px; border: 2px solid #373737; }
  #furnace-left { display: flex; flex-direction: column; align-items: center; gap: 8px; }
  #furnace-progress-wrap { width: 100px; height: 12px; background: #373737; border-radius: 2px; overflow: hidden; }
  #furnace-progress { height: 100%; width: 0%; background: #ffb300; transition: width 0.1s linear; }
  #furnace-fuel-label { font-size: 11px; color: #333; font-weight: bold; }
  #furnace-result { width: 56px; height: 56px; }
  #furnace-hint { font-size: 12px; background: #dcdcdc; padding: 8px; border-radius: 4px; line-height: 1.45; }

  #chest-overlay { display: none; }
  #chest-modal { display: flex; flex-direction: column; gap: 14px; background: #c6c6c6; border: 4px solid #373737; padding: 18px; border-radius: 6px; color: #222; min-width: 540px; max-width: 90vw; max-height: 90vh; overflow-y: auto; box-shadow: 0 10px 30px rgba(0,0,0,0.8); }
  #chest-grid { display: grid; grid-template-columns: repeat(9, 50px); gap: 4px; justify-content: center; background: #8b8b8b; padding: 14px; border: 2px solid #373737; }
  #chest-hint { font-size: 12px; background: #dcdcdc; padding: 8px; border-radius: 4px; line-height: 1.45; }
  .container-inv-wrap { background: #8b8b8b; padding: 14px; border: 2px solid #373737; }
  .container-inv-title { font-size: 12px; font-weight: bold; color: #333; margin-bottom: 6px; }
</style>
</head>
<body>

<div id="cursor-item"></div>

<div id="hud">
  <div id="top-bar">
    <div class="panel-info">
      <b>WASD</b> — Ходьба | <b>Пробел</b> — Прыжок | <b>E</b> — Инвентарь | <b>F</b> — Полёт<br>
      <b>ЛКМ</b> — Ломать | <b>ПКМ</b> — Поставить / Верстак / Печка / Сундук / Съесть / Надеть | <b>Q</b> — Выбросить<br>
      <b>1–9 / Колёсико</b> — Слот | <b>K</b> — Сохранить | <b>L</b> — Загрузить | <b>N</b> — Новый мир
    </div>
    <div class="panel-info" style="text-align: right;">
      <div>Время: <span id="time-label">День</span></div>
      <div>Режим: <span id="mode-label">Выживание</span></div>
      <div>Координаты: <span id="coords-label">0, 0, 0</span></div>
    </div>
  </div>
  <div id="toast">Уведомление</div>
  <div id="crosshair"></div>
  <div id="break-bar-wrap"><div id="break-bar"></div></div>
  <div id="bottom-hud">
    <div id="held-name"></div>
    <div id="stats">
      <span id="oxy-stat">🫧 Кислород 10 / 10</span>
      <span id="hp-stat">❤ ХП 20 / 20</span>
      <span id="food-stat">🍗 Голод 20 / 20</span>
      <span id="armor-stat">🛡 Броня 0 / 20</span>
    </div>
    <div id="hotbar"></div>
  </div>
</div>

<!-- ★★★ НОВОЕ МЕНЮ ★★★ -->
<div id="pause-screen" class="overlay">
  <div id="menu-card">
    <div>
      <div id="menu-title">MINECRAFT</div>
      <div id="menu-sub">клон · ПК-версия v21.0</div>
    </div>

    <button class="menu-btn" id="start-btn">▶ Играть</button>

    <div class="menu-row">
      <button class="menu-btn small" id="menu-new-btn">🌍 Новый мир</button>
      <button class="menu-btn small" id="menu-save-btn">💾 Сохранить</button>
      <button class="menu-btn small" id="menu-load-btn">📂 Загрузить</button>
    </div>

    <button class="menu-btn" id="menu-creative-btn">🎨 Режим: Выживание</button>

    <div class="menu-row">
      <button class="menu-btn small" id="menu-controls-btn">🎮 Управление</button>
      <button class="menu-btn small" id="menu-about-btn">ℹ Об игре</button>
    </div>

    <div id="menu-footer">ESC — пауза · E — инвентарь · F — полёт</div>
  </div>
</div>

<!-- Окно «Управление» -->
<div id="controls-overlay" class="overlay" style="display:none;">
  <div id="craft-modal">
    <div class="modal-header">
      <h2>Управление</h2>
      <button class="close-btn" id="close-controls-btn">Закрыть</button>
    </div>
    <div class="recipes-hint" style="font-size:14px; line-height:1.8;">
      <b>WASD</b> — ходьба<br>
      <b>Пробел</b> — прыжок<br>
      <b>E</b> — инвентарь / крафт<br>
      <b>F</b> — полёт (в креативе)<br>
      <b>ЛКМ</b> — ломать блок<br>
      <b>ПКМ</b> — поставить блок / открыть верстак, печку, сундук / съесть яблоко / надеть броню<br>
      <b>Q</b> — выбросить предмет (Shift+Q — всю стопку)<br>
      <b>1–9 / Колёсико</b> — выбрать слот<br>
      <b>K</b> — сохранить мир<br>
      <b>L</b> — загрузить мир<br>
      <b>N</b> — создать новый мир<br>
      <b>ESC</b> — пауза / меню
    </div>
  </div>
</div>

<!-- Окно «Об игре» -->
<div id="about-overlay" class="overlay" style="display:none;">
  <div id="craft-modal">
    <div class="modal-header">
      <h2>Об игре</h2>
      <button class="close-btn" id="close-about-btn">Закрыть</button>
    </div>
    <div class="recipes-hint" style="font-size:13px; line-height:1.6;">
      <b>Клон Minecraft</b> (ПК-версия v21.0)<br><br>
      • Мир 128×180×128, поверхность на ~140, под землёй ~140 блоков вниз<br>
      • Руды: уголь, железо, золото, алмаз, редстоун, изумруд — по глубине<br>
      • Инструменты: дерево, камень, железо, золото, алмаз — кирка, топор, лопата, меч, мотыга<br>
      • Броня: кожа, железо, золото, алмаз — шлем, нагрудник, штаны, ботинки<br>
      • Печка: плавка руды в слитки, песка в стекло, булыжника в камень<br>
      • Сундук: 27 слотов с лутом (уголь, доски, палки, яблоко, руда, печка)<br>
      • Шахты под землёй (2 штуки): брёвна-опоры, доски-рельсы<br>
      • Деревни убраны — сундук и верстак можно скрафтить и поставить<br><br>
      <b>Режим креатива</b> включается кнопкой в меню: полёт, мгновенная добыча, бесконечные блоки, корзина для удаления.
    </div>
  </div>
</div>

<div id="inv-overlay" class="overlay" style="display:none;">
  <div id="craft-modal">
    <div class="modal-header">
      <h2 id="craft-title">Инвентарь и Крафт (2×2)</h2>
      <button class="close-btn" id="close-inv-btn">Закрыть (E)</button>
    </div>
    <div id="armor-panel">
      <div class="armor-label">БРОНЯ:</div>
      <div id="armor-slots" style="display:flex;gap:4px;"></div>
    </div>
    <div id="trash-panel">
      <div class="trash-label">🗑 КОРЗИНА</div>
      <div id="trash-slot">🗑</div>
      <div style="font-size:12px;color:#aaa;">клик по слоту — удалить предмет из курсора</div>
    </div>
    <div class="craft-area" id="craft-area">
      <div id="craft-grid" class="craft-grid grid-2x2"></div>
      <div class="arrow">➔</div>
      <div id="craft-result" class="ui-slot" title="Забрать результат"></div>
    </div>
    <div style="font-size:12px; font-weight:bold; color:#333;">
      ЛКМ — взять/положить стопку | ПКМ — взять половину / надеть броню / положить 1
    </div>
    <div id="inv-grid" class="inv-grid"></div>
    <div id="creative-panel">
      <h3>🛠 ВСЕ БЛОКИ, РУДЫ, ИНСТРУМЕНТЫ И БРОНЯ (КРЕАТИВ) — клик = 64 шт</h3>
      <div id="creative-grid"></div>
    </div>
    <div class="recipes-hint">
      <b>Рецепты (2×2):</b> 1 Бревно ➔ 4 Доски | 2 Доски ➔ 4 Палки | 4 Доски ➔ Верстак<br>
      <b>Инструменты (3×3):</b> кирка, топор, лопата, меч, мотыга.<br>
      <b>Броня (3×3):</b> шлем, нагрудник, штаны, ботинки.<br>
      <b>Печка (3×3):</b> 8 булыжников по кольцу. ПКМ по печке — плавка.<br>
      <b>Сундук (3×3):</b> 8 досок по кольцу. ПКМ по сундуку — открыть лут.<br>
      <b>Плавка:</b> железная руда ➔ железный слиток | золотая руда ➔ золотой слиток | песок ➔ стекло | булыжник ➔ камень.
    </div>
  </div>
</div>

<div id="furnace-overlay" class="overlay">
  <div id="furnace-modal">
    <div class="modal-header">
      <h2>Печка</h2>
      <button class="close-btn" id="close-furnace-btn">Закрыть</button>
    </div>
    <div id="furnace-area">
      <div id="furnace-left">
        <div id="furnace-input" class="ui-slot" title="Сырьё"></div>
        <div id="furnace-fuel-label">Топливо</div>
        <div id="furnace-fuel" class="ui-slot" title="Топливо"></div>
        <div id="furnace-progress-wrap"><div id="furnace-progress"></div></div>
      </div>
      <div class="arrow">➔</div>
      <div id="furnace-result" class="ui-slot" title="Результат"></div>
    </div>
    <div class="container-inv-wrap">
      <div class="container-inv-title">Инвентарь игрока (ЛКМ — переложить стопку | ПКМ — половину)</div>
      <div id="furnace-inv-grid" class="inv-grid"></div>
    </div>
    <div id="furnace-hint">
      <b>Положи сырьё и топливо.</b> Плавка ~3 сек на предмет.<br>
      Железная руда ➔ Железный слиток | Золотая руда ➔ Золотой слиток | Песок ➔ Стекло | Булыжник ➔ Камень.<br>
      Топливо: 1 уголь = 8 плавок, 1 доска/бревно = 1.5 плавки.
    </div>
  </div>
</div>

<div id="chest-overlay" class="overlay">
  <div id="chest-modal">
    <div class="modal-header">
      <h2>Сундук</h2>
      <button class="close-btn" id="close-chest-btn">Закрыть</button>
    </div>
    <div id="chest-grid"></div>
    <div class="container-inv-wrap">
      <div class="container-inv-title">Инвентарь игрока (ЛКМ — переложить стопку | ПКМ — половину)</div>
      <div id="chest-inv-grid" class="inv-grid"></div>
    </div>
    <div id="chest-hint">
      ЛКМ — взять/положить всю стопку | ПКМ — взять половину или положить 1. После опустошения сундук можно забрать (ЛКМ по блоку).
    </div>
  </div>
</div>

<script src="https://cdnjs.cloudflare.com/ajax/libs/three.js/r128/three.min.js"></script>
<script>
const WORLD_SIZE = 128;
const WORLD_HEIGHT = 180;
const SURFACE_BASE = 140;
const WATER_LEVEL = 6;
const SAVE_KEY = 'mc_clone_v21';

const ITEMS = {
  0:  { name: 'Воздух', block: false },
  1:  { name: 'Дёрн', block: true, hardness: 0.7, tool: 'shovel', drop: 2 },
  2:  { name: 'Земля', block: true, hardness: 0.6, tool: 'shovel', drop: 2 },
  3:  { name: 'Камень', block: true, hardness: 4.5, tool: 'pickaxe', requireTool: true, drop: 11 },
  4:  { name: 'Песок', block: true, hardness: 0.6, tool: 'shovel', drop: 4 },
  5:  { name: 'Дубовое бревно', block: true, hardness: 1.5, tool: 'axe', drop: 5 },
  6:  { name: 'Листва', block: true, hardness: 0.3, tool: 'none', drop: 9, dropChance: 0.25 },
  7:  { name: 'Вода', block: true, liquid: true },
  8:  { name: 'Доски', block: true, hardness: 1.2, tool: 'axe', drop: 8 },
  9:  { name: 'Яблоко', block: false, food: 5 },
  10: { name: 'Верстак', block: true, hardness: 1.4, tool: 'axe', drop: 10, interactive: true },
  11: { name: 'Булыжник', block: true, hardness: 4.0, tool: 'pickaxe', requireTool: true, drop: 11 },
  12: { name: 'Палка', block: false },
  13: { name: 'Деревянная кирка', block: false, toolType: 'pickaxe', speed: 3.5 },
  14: { name: 'Деревянный топор', block: false, toolType: 'axe', speed: 2.5 },
  15: { name: 'Деревянная лопата', block: false, toolType: 'shovel', speed: 2.5 },
  16: { name: 'Каменная кирка', block: false, toolType: 'pickaxe', speed: 6.0 },
  17: { name: 'Каменный топор', block: false, toolType: 'axe', speed: 4.5 },
  18: { name: 'Каменная лопата', block: false, toolType: 'shovel', speed: 4.5 },
  19: { name: 'Угольная руда', block: true, hardness: 5.0, tool: 'pickaxe', requireTool: true, drop: 20 },
  20: { name: 'Уголь', block: false },
  21: { name: 'Железная руда', block: true, hardness: 6.0, tool: 'pickaxe', requireTool: true, drop: 22 },
  22: { name: 'Железо (сырьё)', block: false },
  23: { name: 'Золотая руда', block: true, hardness: 6.5, tool: 'pickaxe', requireTool: true, drop: 24 },
  24: { name: 'Золото (сырьё)', block: false },
  25: { name: 'Алмазная руда', block: true, hardness: 8.0, tool: 'pickaxe', requireTool: true, drop: 26 },
  26: { name: 'Алмаз', block: false },
  27: { name: 'Редстоуновая руда', block: true, hardness: 6.0, tool: 'pickaxe', requireTool: true, drop: 28 },
  28: { name: 'Редстоун', block: false },
  29: { name: 'Изумрудная руда', block: true, hardness: 8.0, tool: 'pickaxe', requireTool: true, drop: 30 },
  30: { name: 'Изумруд', block: false },
  31: { name: 'Железная кирка', block: false, toolType: 'pickaxe', speed: 9.0 },
  32: { name: 'Железный топор', block: false, toolType: 'axe', speed: 7.0 },
  33: { name: 'Железная лопата', block: false, toolType: 'shovel', speed: 7.0 },
  34: { name: 'Железный меч', block: false, toolType: 'sword', speed: 2.0 },
  35: { name: 'Железная мотыга', block: false, toolType: 'hoe', speed: 3.0 },
  36: { name: 'Золотая кирка', block: false, toolType: 'pickaxe', speed: 12.0 },
  37: { name: 'Золотой топор', block: false, toolType: 'axe', speed: 9.0 },
  38: { name: 'Золотая лопата', block: false, toolType: 'shovel', speed: 9.0 },
  39: { name: 'Золотой меч', block: false, toolType: 'sword', speed: 2.0 },
  40: { name: 'Золотая мотыга', block: false, toolType: 'hoe', speed: 4.0 },
  41: { name: 'Алмазная кирка', block: false, toolType: 'pickaxe', speed: 14.0 },
  42: { name: 'Алмазный топор', block: false, toolType: 'axe', speed: 11.0 },
  43: { name: 'Алмазная лопата', block: false, toolType: 'shovel', speed: 11.0 },
  44: { name: 'Алмазный меч', block: false, toolType: 'sword', speed: 2.0 },
  45: { name: 'Алмазная мотыга', block: false, toolType: 'hoe', speed: 5.0 },
  46: { name: 'Кожаный шлем', block: false, armor: 'helmet', armorPoints: 1 },
  47: { name: 'Кожаный нагрудник', block: false, armor: 'chestplate', armorPoints: 3 },
  48: { name: 'Кожаные штаны', block: false, armor: 'leggings', armorPoints: 2 },
  49: { name: 'Кожаные ботинки', block: false, armor: 'boots', armorPoints: 1 },
  50: { name: 'Железный шлем', block: false, armor: 'helmet', armorPoints: 2 },
  51: { name: 'Железный нагрудник', block: false, armor: 'chestplate', armorPoints: 6 },
  52: { name: 'Железные штаны', block: false, armor: 'leggings', armorPoints: 5 },
  53: { name: 'Железные ботинки', block: false, armor: 'boots', armorPoints: 2 },
  54: { name: 'Золотой шлем', block: false, armor: 'helmet', armorPoints: 2 },
  55: { name: 'Золотой нагрудник', block: false, armor: 'chestplate', armorPoints: 5 },
  56: { name: 'Золотые штаны', block: false, armor: 'leggings', armorPoints: 3 },
  57: { name: 'Золотые ботинки', block: false, armor: 'boots', armorPoints: 1 },
  58: { name: 'Алмазный шлем', block: false, armor: 'helmet', armorPoints: 3 },
  59: { name: 'Алмазный нагрудник', block: false, armor: 'chestplate', armorPoints: 8 },
  60: { name: 'Алмазные штаны', block: false, armor: 'leggings', armorPoints: 6 },
  61: { name: 'Алмазные ботинки', block: false, armor: 'boots', armorPoints: 3 },
  62: { name: 'Сундук', block: true, hardness: 1.5, tool: 'axe', drop: 62, interactive: true },
  63: { name: 'Печка', block: true, hardness: 3.5, tool: 'pickaxe', requireTool: true, drop: 63, interactive: true },
  64: { name: 'Железный слиток', block: false },
  65: { name: 'Золотой слиток', block: false },
  66: { name: 'Стекло', block: true, hardness: 0.3, tool: 'none', drop: 66 }
};

const textures = {};
const itemIcons = {};

function createPixelCanvas(drawFn) {
  const c = document.createElement('canvas'); c.width = 16; c.height = 16;
  const ctx = c.getContext('2d'); drawFn(ctx); return c;
}
function noiseFill(ctx, baseColors) {
  const len = baseColors.length;
  for (let y = 0; y < 16; y++) for (let x = 0; x < 16; x++) {
    ctx.fillStyle = baseColors[(x * 7 + y * 13 + ((x ^ y) * 3)) % len]; ctx.fillRect(x, y, 1, 1);
  }
}
function oreCanvas(spots, colors) {
  return createPixelCanvas(ctx => {
    noiseFill(ctx, ['#888888', '#777777', '#999999', '#6c6c6c']);
    ctx.fillStyle = colors[0];
    for (const [sx, sy] of spots) { ctx.fillRect(sx, sy, 2, 2); ctx.fillRect(sx+1, sy+1, 1, 1); }
    if (colors[1]) { ctx.fillStyle = colors[1]; for (const [sx, sy] of spots) ctx.fillRect(sx, sy, 1, 1); }
  });
}
function drawTool(headColor, type) {
  return createPixelCanvas(ctx => {
    ctx.fillStyle = '#6e4e2a';
    for (let i = 2; i < 12; i++) ctx.fillRect(i, 15 - i, 2, 2);
    ctx.fillStyle = headColor;
    if (type === 'pickaxe') { ctx.fillRect(5, 2, 7, 2); ctx.fillRect(11, 3, 2, 2); ctx.fillRect(12, 5, 2, 5); }
    else if (type === 'axe') { ctx.fillRect(8, 2, 5, 5); ctx.fillRect(10, 7, 3, 2); }
    else if (type === 'shovel') { ctx.fillRect(10, 2, 4, 4); }
    else if (type === 'sword') { for (let i = 0; i < 8; i++) ctx.fillRect(3 + i, 11 - i, 2, 2); ctx.fillRect(2, 10, 4, 2); ctx.fillRect(6, 12, 2, 2); }
    else if (type === 'hoe') { ctx.fillRect(4, 2, 5, 2); ctx.fillRect(3, 3, 2, 4); }
  });
}
function drawArmor(color, type) {
  return createPixelCanvas(ctx => {
    ctx.fillStyle = color;
    if (type === 'helmet') { ctx.fillRect(4, 3, 8, 6); ctx.fillRect(3, 5, 10, 4); ctx.fillStyle = 'rgba(0,0,0,0.35)'; ctx.fillRect(6, 6, 4, 3); }
    else if (type === 'chestplate') { ctx.fillRect(4, 2, 8, 3); ctx.fillRect(2, 5, 3, 8); ctx.fillRect(11, 5, 3, 8); ctx.fillRect(5, 5, 6, 9); ctx.fillStyle = 'rgba(0,0,0,0.25)'; ctx.fillRect(6, 7, 4, 5); }
    else if (type === 'leggings') { ctx.fillRect(4, 2, 8, 4); ctx.fillRect(4, 6, 3, 9); ctx.fillRect(9, 6, 3, 9); ctx.fillStyle = 'rgba(0,0,0,0.25)'; ctx.fillRect(7, 6, 2, 8); }
    else if (type === 'boots') { ctx.fillRect(3, 6, 4, 7); ctx.fillRect(9, 6, 4, 7); ctx.fillRect(2, 12, 6, 2); ctx.fillRect(8, 12, 6, 2); }
  });
}
function drawIngot(color) {
  return createPixelCanvas(ctx => {
    ctx.fillStyle = color; ctx.fillRect(3, 6, 10, 5);
    ctx.fillStyle = 'rgba(255,255,255,0.35)'; ctx.fillRect(4, 6, 8, 1);
    ctx.fillStyle = 'rgba(0,0,0,0.25)'; ctx.fillRect(3, 10, 10, 1);
  });
}

function generateAssets() {
  const oreSpotsA = [[2,4],[9,3],[5,9],[11,10],[7,6],[13,7],[3,12],[10,13]];
  const oreSpotsB = [[3,3],[10,4],[5,10],[12,11],[7,7],[13,3],[2,13],[9,13]];
  const raw = {
    1: createPixelCanvas(ctx => { noiseFill(ctx, ['#5b8731', '#679938', '#4f762a']); ctx.fillStyle = '#79553a'; ctx.fillRect(0, 5, 16, 11); }),
    2: createPixelCanvas(ctx => noiseFill(ctx, ['#79553a', '#6b4a32', '#865f42'])),
    3: createPixelCanvas(ctx => noiseFill(ctx, ['#888888', '#777777', '#999999', '#6c6c6c'])),
    4: createPixelCanvas(ctx => noiseFill(ctx, ['#dfd59e', '#d5ca8f', '#e7deab'])),
    5: createPixelCanvas(ctx => { noiseFill(ctx, ['#634a2e', '#543e26', '#725636']); ctx.fillStyle = '#3e2d1b'; for (let x = 2; x < 16; x += 4) ctx.fillRect(x, 0, 1, 16); }),
    6: createPixelCanvas(ctx => noiseFill(ctx, ['#3a6e24', '#2d571b', '#48852e'])),
    7: createPixelCanvas(ctx => { ctx.fillStyle = 'rgba(40,110,230,0.68)'; ctx.fillRect(0,0,16,16); }),
    8: createPixelCanvas(ctx => { noiseFill(ctx, ['#b4905a', '#a3804e', '#c29c64']); ctx.fillStyle = '#7c6038'; ctx.fillRect(0,3,16,1); ctx.fillRect(0,7,16,1); ctx.fillRect(0,11,16,1); ctx.fillRect(0,15,16,1); }),
    9: createPixelCanvas(ctx => { ctx.fillStyle = '#d92626'; ctx.fillRect(4,4,8,9); ctx.fillRect(3,5,10,7); ctx.fillStyle = '#ff6b6b'; ctx.fillRect(5,5,2,2); ctx.fillStyle = '#5c3a1e'; ctx.fillRect(7,2,2,3); ctx.fillStyle = '#4caf50'; ctx.fillRect(9,2,3,2); }),
    10: createPixelCanvas(ctx => { noiseFill(ctx, ['#9e7744', '#8a6638']); ctx.fillStyle = '#4a3319'; ctx.fillRect(0,0,16,2); ctx.fillRect(0,0,2,16); ctx.fillRect(14,0,2,16); ctx.fillRect(4,4,3,3); ctx.fillRect(9,4,3,3); ctx.fillRect(4,9,3,3); ctx.fillRect(9,9,3,3); }),
    11: createPixelCanvas(ctx => { noiseFill(ctx, ['#7a7a7a', '#636363', '#8f8f8f', '#525252']); ctx.fillStyle = '#444'; ctx.fillRect(0,4,16,1); ctx.fillRect(0,10,16,1); ctx.fillRect(6,0,1,5); ctx.fillRect(11,5,1,6); ctx.fillRect(4,11,1,5); }),
    12: createPixelCanvas(ctx => { ctx.fillStyle = '#6e4e2a'; for (let i = 3; i < 13; i++) ctx.fillRect(i, 15 - i, 2, 2); }),
    19: oreCanvas(oreSpotsB, ['#1a1a1a', '#333']),
    20: createPixelCanvas(ctx => { ctx.fillStyle = '#1a1a1a'; ctx.fillRect(4,4,8,8); ctx.fillRect(3,6,10,4); ctx.fillStyle = '#333'; ctx.fillRect(5,5,2,2); ctx.fillRect(9,8,2,2); }),
    21: oreCanvas(oreSpotsA, ['#d9a066', '#f0c080']),
    22: createPixelCanvas(ctx => { ctx.fillStyle = '#a8a8a8'; ctx.fillRect(4,4,8,8); ctx.fillStyle = '#d9a066'; ctx.fillRect(5,5,2,2); ctx.fillRect(9,5,2,2); ctx.fillRect(5,9,2,2); ctx.fillRect(9,9,2,2); ctx.fillStyle = '#6c6c6c'; ctx.fillRect(6,7,4,2); }),
    23: oreCanvas(oreSpotsB, ['#f2c14e', '#fff2a0']),
    24: createPixelCanvas(ctx => { ctx.fillStyle = '#f2c14e'; ctx.fillRect(4,4,8,8); ctx.fillStyle = '#fff2a0'; ctx.fillRect(5,5,3,3); ctx.fillStyle = '#b8860b'; ctx.fillRect(9,9,2,2); }),
    25: oreCanvas(oreSpotsA, ['#5ee0e0', '#b0f8f8']),
    26: createPixelCanvas(ctx => { ctx.fillStyle = '#5ee0e0'; ctx.beginPath(); ctx.moveTo(8,3); ctx.lineTo(13,8); ctx.lineTo(8,13); ctx.lineTo(3,8); ctx.closePath(); ctx.fill(); ctx.fillStyle = '#b0f8f8'; ctx.fillRect(7,6,2,2); ctx.fillStyle = '#2a9d9d'; ctx.fillRect(8,10,2,2); }),
    27: oreCanvas(oreSpotsB, ['#c0392b', '#ff5a4a']),
    28: createPixelCanvas(ctx => { ctx.fillStyle = '#c0392b'; ctx.fillRect(4,4,8,8); ctx.fillStyle = '#ff5a4a'; ctx.fillRect(5,5,2,2); ctx.fillRect(9,8,2,2); ctx.fillStyle = '#7a1f1f'; ctx.fillRect(9,5,2,2); ctx.fillRect(5,9,2,2); }),
    29: oreCanvas(oreSpotsA, ['#2ecc71', '#a8ffd0']),
    30: createPixelCanvas(ctx => { ctx.fillStyle = '#2ecc71'; ctx.beginPath(); ctx.moveTo(8,3); ctx.lineTo(12,6); ctx.lineTo(12,10); ctx.lineTo(8,13); ctx.lineTo(4,10); ctx.lineTo(4,6); ctx.closePath(); ctx.fill(); ctx.fillStyle = '#a8ffd0'; ctx.fillRect(7,5,2,2); ctx.fillStyle = '#1a8a4a'; ctx.fillRect(8,9,2,2); }),
    62: createPixelCanvas(ctx => {
      noiseFill(ctx, ['#9e6b3a', '#8a5c2e']);
      ctx.fillStyle = '#4a3319'; ctx.fillRect(0, 0, 16, 2); ctx.fillRect(0, 14, 16, 2); ctx.fillRect(0, 0, 2, 16); ctx.fillRect(14, 0, 2, 16);
      ctx.fillRect(0, 7, 16, 2);
      ctx.fillStyle = '#facc15'; ctx.fillRect(7, 6, 2, 4);
    }),
    63: createPixelCanvas(ctx => {
      noiseFill(ctx, ['#7d7d7d', '#6a6a6a', '#8a8a8a', '#5e5e5e']);
      ctx.fillStyle = '#3a3a3a';
      ctx.fillRect(0, 0, 16, 2); ctx.fillRect(0, 14, 16, 2);
      ctx.fillRect(0, 0, 2, 16); ctx.fillRect(14, 0, 2, 16);
      ctx.fillStyle = '#9a9a9a'; ctx.fillRect(2, 2, 12, 3);
      ctx.fillStyle = '#6e6e6e'; ctx.fillRect(2, 5, 12, 1);
      ctx.fillStyle = '#1a1a1a'; ctx.fillRect(3, 7, 10, 6);
      ctx.fillStyle = '#0a0a0a'; ctx.fillRect(4, 8, 8, 4);
      ctx.fillStyle = '#ff8c00'; ctx.fillRect(5, 10, 6, 2);
      ctx.fillStyle = '#ffb300'; ctx.fillRect(6, 9, 4, 3);
      ctx.fillStyle = '#ffe066'; ctx.fillRect(7, 10, 2, 2);
      ctx.fillStyle = '#ff6600'; ctx.fillRect(5, 11, 1, 1); ctx.fillRect(10, 11, 1, 1);
    }),
    64: drawIngot('#c0c0c0'),
    65: drawIngot('#f2c14e'),
    66: createPixelCanvas(ctx => {
      ctx.fillStyle = 'rgba(180, 230, 255, 0.5)'; ctx.fillRect(0, 0, 16, 16);
      ctx.strokeStyle = '#dfefff'; ctx.lineWidth = 1;
      ctx.strokeRect(0.5, 0.5, 15, 15);
      ctx.beginPath(); ctx.moveTo(2, 13); ctx.lineTo(6, 9); ctx.stroke();
      ctx.beginPath(); ctx.moveTo(4, 13); ctx.lineTo(6, 11); ctx.stroke();
    })
  };
  raw[13] = drawTool('#b4905a', 'pickaxe'); raw[14] = drawTool('#b4905a', 'axe'); raw[15] = drawTool('#b4905a', 'shovel');
  raw[16] = drawTool('#888888', 'pickaxe'); raw[17] = drawTool('#888888', 'axe'); raw[18] = drawTool('#888888', 'shovel');
  raw[31] = drawTool('#d0d0d0', 'pickaxe'); raw[32] = drawTool('#d0d0d0', 'axe'); raw[33] = drawTool('#d0d0d0', 'shovel'); raw[34] = drawTool('#d0d0d0', 'sword'); raw[35] = drawTool('#d0d0d0', 'hoe');
  raw[36] = drawTool('#f2c14e', 'pickaxe'); raw[37] = drawTool('#f2c14e', 'axe'); raw[38] = drawTool('#f2c14e', 'shovel'); raw[39] = drawTool('#f2c14e', 'sword'); raw[40] = drawTool('#f2c14e', 'hoe');
  raw[41] = drawTool('#5ee0e0', 'pickaxe'); raw[42] = drawTool('#5ee0e0', 'axe'); raw[43] = drawTool('#5ee0e0', 'shovel'); raw[44] = drawTool('#5ee0e0', 'sword'); raw[45] = drawTool('#5ee0e0', 'hoe');
  raw[46] = drawArmor('#a06a3a', 'helmet'); raw[47] = drawArmor('#a06a3a', 'chestplate'); raw[48] = drawArmor('#a06a3a', 'leggings'); raw[49] = drawArmor('#a06a3a', 'boots');
  raw[50] = drawArmor('#d0d0d0', 'helmet'); raw[51] = drawArmor('#d0d0d0', 'chestplate'); raw[52] = drawArmor('#d0d0d0', 'leggings'); raw[53] = drawArmor('#d0d0d0', 'boots');
  raw[54] = drawArmor('#f2c14e', 'helmet'); raw[55] = drawArmor('#f2c14e', 'chestplate'); raw[56] = drawArmor('#f2c14e', 'leggings'); raw[57] = drawArmor('#f2c14e', 'boots');
  raw[58] = drawArmor('#5ee0e0', 'helmet'); raw[59] = drawArmor('#5ee0e0', 'chestplate'); raw[60] = drawArmor('#5ee0e0', 'leggings'); raw[61] = drawArmor('#5ee0e0', 'boots');

  for (const id in raw) {
    itemIcons[id] = raw[id].toDataURL();
    if (ITEMS[id] && ITEMS[id].block) {
      const tex = new THREE.CanvasTexture(raw[id]);
      tex.magFilter = THREE.NearestFilter; tex.minFilter = THREE.NearestFilter;
      textures[id] = new THREE.MeshLambertMaterial({ map: tex, transparent: id == 7 || id == 6 || id == 66, opacity: id == 7 ? 0.72 : (id == 66 ? 0.6 : 1.0) });
    }
  }
}

const scene = new THREE.Scene();
const SKY_DAY = new THREE.Color(0x87CEEB);
const SKY_NIGHT = new THREE.Color(0x0b132b);
scene.background = SKY_DAY.clone();
scene.fog = new THREE.Fog(0x87CEEB, 30, 85);

const camera = new THREE.PerspectiveCamera(72, window.innerWidth / window.innerHeight, 0.1, 150);
const renderer = new THREE.WebGLRenderer({ antialias: false });
renderer.setSize(window.innerWidth, window.innerHeight);
document.body.appendChild(renderer.domElement);

const ambientLight = new THREE.AmbientLight(0xffffff, 0.65);
scene.add(ambientLight);
const sunLight = new THREE.DirectionalLight(0xffffff, 0.7);
sunLight.position.set(50, 100, 40);
scene.add(sunLight);

const world = new Uint8Array(WORLD_SIZE * WORLD_HEIGHT * WORLD_SIZE);
const blockMeshes = new Map();
const meshList = [];
const boxGeo = new THREE.BoxGeometry(1, 1, 1);
const activeWater = new Map();

const droppedItems = [];

function makeDropMesh(id) {
  if (ITEMS[id] && ITEMS[id].block && textures[id]) {
    const g = new THREE.BoxGeometry(0.3, 0.3, 0.3);
    return new THREE.Mesh(g, textures[id]);
  }
  const tex = new THREE.TextureLoader().load(itemIcons[id] || '');
  tex.magFilter = THREE.NearestFilter; tex.minFilter = THREE.NearestFilter;
  const mat = new THREE.SpriteMaterial({ map: tex, transparent: true });
  return new THREE.Sprite(mat);
}

function spawnDrop(id, count, x, y, z, vx = 0, vy = 2, vz = 0) {
  if (!id || count <= 0) return;
  const mesh = makeDropMesh(id);
  if (mesh.isSprite) mesh.scale.set(0.45, 0.45, 0.45);
  mesh.position.set(x, y, z);
  scene.add(mesh);
  droppedItems.push({ mesh, id, count, vx, vy, vz, age: 0 });
}

function updateDrops(dt) {
  const px = player.pos.x, py = player.pos.y, pz = player.pos.z;
  for (let i = droppedItems.length - 1; i >= 0; i--) {
    const d = droppedItems[i];
    d.age += dt;
    d.vy -= 18 * dt;
    d.mesh.position.x += d.vx * dt;
    d.mesh.position.y += d.vy * dt;
    d.mesh.position.z += d.vz * dt;
    const by = Math.floor(d.mesh.position.y - 0.16);
    if (isSolid(d.mesh.position.x, d.mesh.position.y - 0.16, d.mesh.position.z)) {
      d.mesh.position.y = by + 1 + 0.16;
      d.vy = 0; d.vx *= 0.6; d.vz *= 0.6;
    }
    const dx = px - d.mesh.position.x, dy = (py - 0.5) - d.mesh.position.y, dz = pz - d.mesh.position.z;
    const dist = Math.sqrt(dx*dx + dy*dy + dz*dz);
    if (dist < 2.2) { d.mesh.position.x += dx * 0.15; d.mesh.position.y += dy * 0.15; d.mesh.position.z += dz * 0.15; }
    if (dist < 0.8 && d.age > 0.3) {
      if (addItem(d.id, d.count)) { scene.remove(d.mesh); droppedItems.splice(i, 1); }
    }
    if (d.mesh.isSprite) d.mesh.position.y += Math.sin(d.age * 3) * 0.002;
    else d.mesh.rotation.y += dt * 3;
  }
}

function dropFromPlayer(id, count) {
  if (!id || count <= 0) return;
  const dirX = -Math.sin(player.yaw), dirZ = -Math.cos(player.yaw);
  const x = player.pos.x + dirX * 0.8;
  const y = player.pos.y - 0.3;
  const z = player.pos.z + dirZ * 0.8;
  spawnDrop(id, count, x, y, z, dirX * 4, 2.5, dirZ * 4);
}

function idx(x, y, z) { return x + z * WORLD_SIZE + y * WORLD_SIZE * WORLD_SIZE; }
function getBlock(x, y, z) {
  if (x < 0 || x >= WORLD_SIZE || y < 0 || y >= WORLD_HEIGHT || z < 0 || z >= WORLD_SIZE) return 0;
  return world[idx(x, y, z)];
}
function scheduleWaterNeighbors(x, y, z) {
  const dirs = [[0,0,0],[1,0,0],[-1,0,0],[0,1,0],[0,-1,0],[0,0,1],[0,0,-1]];
  for (const [dx, dy, dz] of dirs) {
    const nx = x + dx, ny = y + dy, nz = z + dz;
    if (getBlock(nx, ny, nz) === 7) {
      const k = `${nx},${ny},${nz}`;
      if (!activeWater.has(k)) activeWater.set(k, 0);
    }
  }
}
function setBlock(x, y, z, id, updateVisual = true, spreadLevel = 0) {
  if (x < 0 || x >= WORLD_SIZE || y < 0 || y >= WORLD_HEIGHT || z < 0 || z >= WORLD_SIZE) return;
  const oldId = world[idx(x, y, z)];
  world[idx(x, y, z)] = id;
  const key = `${x},${y},${z}`;
  if (id === 7) activeWater.set(key, spreadLevel); else activeWater.delete(key);
  if (updateVisual) {
    updateBlockVisual(x, y, z);
    updateBlockVisual(x+1, y, z); updateBlockVisual(x-1, y, z);
    updateBlockVisual(x, y+1, z); updateBlockVisual(x, y-1, z);
    updateBlockVisual(x, y, z+1); updateBlockVisual(x, y, z-1);
    if (id === 0 || id === 7 || oldId === 7) scheduleWaterNeighbors(x, y, z);
  }
}
function stepWaterFlow() {
  if (activeWater.size === 0) return;
  const current = Array.from(activeWater.entries());
  activeWater.clear();
  for (const [key, level] of current) {
    const [x, y, z] = key.split(',').map(Number);
    if (getBlock(x, y, z) !== 7) continue;
    if (y > 0 && getBlock(x, y - 1, z) === 0) { setBlock(x, y - 1, z, 7, true, 0); continue; }
    const below = getBlock(x, y - 1, z);
    if (below !== 0 && below !== 7 && level < 4) {
      const sideDirs = [[1,0,0],[-1,0,0],[0,0,1],[0,0,-1]];
      for (const [dx, dy, dz] of sideDirs) {
        const nx = x + dx, nz = z + dz;
        if (nx >= 0 && nx < WORLD_SIZE && nz >= 0 && nz < WORLD_SIZE) {
          if (getBlock(nx, y, nz) === 0) setBlock(nx, y, nz, 7, true, level + 1);
        }
      }
    }
  }
}
function isExposed(x, y, z) {
  const self = getBlock(x, y, z);
  if (self === 0) return false;
  const dirs = [[1,0,0],[-1,0,0],[0,1,0],[0,-1,0],[0,0,1],[0,0,-1]];
  for (const [dx, dy, dz] of dirs) {
    const nb = getBlock(x+dx, y+dy, z+dz);
    if (nb === 0 || nb === 6) return true;
    if (nb === 7 && self !== 7) return true;
  }
  return false;
}
function updateBlockVisual(x, y, z) {
  if (x < 0 || x >= WORLD_SIZE || y < 0 || y >= WORLD_HEIGHT || z < 0 || z >= WORLD_SIZE) return;
  const key = `${x},${y},${z}`;
  const id = getBlock(x, y, z);
  const existing = blockMeshes.get(key);
  if (id === 0) {
    if (existing) { scene.remove(existing); blockMeshes.delete(key); const i = meshList.indexOf(existing); if (i !== -1) meshList.splice(i, 1); }
    return;
  }
  if (!isExposed(x, y, z)) {
    if (existing) { scene.remove(existing); blockMeshes.delete(key); const i = meshList.indexOf(existing); if (i !== -1) meshList.splice(i, 1); }
    return;
  }
  if (existing) existing.material = textures[id];
  else {
    const mesh = new THREE.Mesh(boxGeo, textures[id]);
    mesh.position.set(x + 0.5, y + 0.5, z + 0.5);
    mesh.userData = { x, y, z };
    scene.add(mesh);
    blockMeshes.set(key, mesh);
    meshList.push(mesh);
  }
}
function rebuildAllVisuals() {
  for (const m of blockMeshes.values()) scene.remove(m);
  blockMeshes.clear();
  meshList.length = 0;
  for (let y = 0; y < WORLD_HEIGHT; y++) {
    for (let z = 0; z < WORLD_SIZE; z++) {
      for (let x = 0; x < WORLD_SIZE; x++) {
        const id = getBlock(x, y, z);
        if (id !== 0 && isExposed(x, y, z)) {
          const mesh = new THREE.Mesh(boxGeo, textures[id]);
          mesh.position.set(x + 0.5, y + 0.5, z + 0.5);
          mesh.userData = { x, y, z };
          scene.add(mesh);
          blockMeshes.set(`${x},${y},${z}`, mesh);
          meshList.push(mesh);
        }
      }
    }
  }
}

function carveTunnel(x0, z0, y, len, dx, dz) {
  let x = x0, z = z0;
  for (let i = 0; i < len; i++) {
    for (let ox = -1; ox <= 1; ox++) for (let oz = -1; oz <= 1; oz++) for (let oy = 0; oy <= 1; oy++) {
      const bx = x + ox, bz = z + oz, by = y + oy;
      if (bx > 1 && bx < WORLD_SIZE - 2 && bz > 1 && bz < WORLD_SIZE - 2 && by > 2 && by < SURFACE_BASE - 3) setBlock(bx, by, bz, 0, false);
    }
    if (i % 6 === 0) {
      const supportX = x - dx, supportZ = z - dz;
      if (supportX > 1 && supportX < WORLD_SIZE - 2 && supportZ > 1 && supportZ < WORLD_SIZE - 2) {
        setBlock(supportX, y, supportZ, 5, false); setBlock(supportX, y + 1, supportZ, 5, false); setBlock(x, y + 2, z, 5, false);
      }
    }
    if (i % 2 === 0) setBlock(x, y - 1, z, 8, false);
    x += dx; z += dz;
  }
}
function generateShaft(startX, startZ, baseY) {
  carveTunnel(startX, startZ, baseY, 25, 1, 0);
  carveTunnel(startX + 12, startZ, baseY, 18, 0, 1);
  carveTunnel(startX + 12, startZ - 8, baseY - 3, 16, 0, 1);
  carveTunnel(startX + 6, startZ + 8, baseY + 2, 14, 1, 0);
}

function generateWorld() {
  world.fill(0); activeWater.clear();
  const seed = Math.random() * 100; const rnd = Math.random;
  for (let x = 0; x < WORLD_SIZE; x++) for (let z = 0; z < WORLD_SIZE; z++) {
    const surface = Math.floor(SURFACE_BASE + Math.sin(x * 0.08 + seed) * 3 + Math.cos(z * 0.08 + seed) * 3 + Math.sin((x + z) * 0.04) * 2);
    const h = Math.max(surface, WATER_LEVEL);
    for (let y = 0; y < WORLD_HEIGHT; y++) {
      if (y > h) continue;
      if (y < h - 3) setBlock(x, y, z, 3, false);
      else if (y < h) setBlock(x, y, z, 2, false);
      else if (y === h) setBlock(x, y, z, h <= WATER_LEVEL + 1 ? 4 : 1, false);
      else if (y <= WATER_LEVEL) world[idx(x, y, z)] = 7;
    }
    for (let y = 3; y < SURFACE_BASE; y++) {
      if (world[idx(x, y, z)] !== 3) continue;
      const depth = SURFACE_BASE - y; const r = rnd();
      if (depth > 95 && r < 0.004) { setBlock(x, y, z, 25, false); continue; }
      if (depth > 85 && r < 0.010) { setBlock(x, y, z, 29, false); continue; }
      if (depth > 75 && r < 0.020) { setBlock(x, y, z, 23, false); continue; }
      if (depth > 55 && r < 0.045) { setBlock(x, y, z, 27, false); continue; }
      if (depth > 30 && r < 0.090) { setBlock(x, y, z, 21, false); continue; }
      if (depth > 5  && r < 0.160) { setBlock(x, y, z, 19, false); continue; }
    }
    if (h > WATER_LEVEL + 1 && x > 4 && x < WORLD_SIZE - 5 && z > 4 && z < WORLD_SIZE - 5 && rnd() < 0.012) {
      const trunkH = 4 + Math.floor(rnd() * 2);
      for (let ty = 1; ty <= trunkH; ty++) setBlock(x, h + ty, z, 5, false);
      for (let lx = -2; lx <= 2; lx++) for (let lz = -2; lz <= 2; lz++) for (let ly = trunkH - 1; ly <= trunkH + 1; ly++) {
        if (Math.abs(lx) + Math.abs(lz) + Math.abs(ly - trunkH) <= 3 && getBlock(x+lx, h+ly, z+lz) === 0) setBlock(x+lx, h+ly, z+lz, 6, false);
      }
    }
  }
  generateShaft(20 + Math.floor(rnd() * 20), 20 + Math.floor(rnd() * 20), SURFACE_BASE - 35 - Math.floor(rnd() * 15));
  generateShaft(70 + Math.floor(rnd() * 20), 60 + Math.floor(rnd() * 20), SURFACE_BASE - 45 - Math.floor(rnd() * 15));
  rebuildAllVisuals();
  initChests();
}

const chests = new Map();

function randLoot() {
  const slots = Array.from({ length: 27 }, () => ({ id: 0, count: 0 }));
  const stackCount = 2 + Math.floor(Math.random() * 4);
  const possible = [
    { id: 20, min: 2, max: 8 },
    { id: 8,  min: 4, max: 12 },
    { id: 12, min: 1, max: 4 },
    { id: 9,  min: 1, max: 3 },
    { id: 22, min: 1, max: 3 },
    { id: 24, min: 1, max: 2 },
    { id: 63, min: 1, max: 1 }
  ];
  for (let i = 0; i < stackCount; i++) {
    const pick = possible[Math.floor(Math.random() * possible.length)];
    const c = pick.min + Math.floor(Math.random() * (pick.max - pick.min + 1));
    const slot = Math.floor(Math.random() * 27);
    if (slots[slot].id === 0) slots[slot] = { id: pick.id, count: c };
  }
  return slots;
}

function initChests() {
  chests.clear();
  for (let y = 0; y < WORLD_HEIGHT; y++) for (let z = 0; z < WORLD_SIZE; z++) for (let x = 0; x < WORLD_SIZE; x++) {
    if (world[idx(x, y, z)] === 62) chests.set(`${x},${y},${z}`, { slots: randLoot(), looted: false });
  }
}

const inventory = Array.from({ length: 18 }, () => ({ id: 0, count: 0 }));
let selectedSlot = 0;
let isCraftOpen = false;
let craftGridSize = 2;
let craftSlots = Array.from({ length: 9 }, () => ({ id: 0, count: 0 }));
let craftOutput = { id: 0, count: 0 };
let cursorItem = { id: 0, count: 0 };
let creative = false;

const armorSlots = { helmet: { id: 0, count: 0 }, chestplate: { id: 0, count: 0 }, leggings: { id: 0, count: 0 }, boots: { id: 0, count: 0 } };
const ARMOR_ORDER = ['helmet', 'chestplate', 'leggings', 'boots'];

let furnaceOpen = false;
const furnaceSlots = {
  input: { id: 0, count: 0 },
  fuel: { id: 0, count: 0 },
  output: { id: 0, count: 0 }
};
let furnaceProgress = 0;
let furnaceBurnTime = 0;

const SMELT_RECIPES = { 22: 64, 24: 65, 4: 66, 11: 3 };
const FUEL_VALUES = { 20: 8, 8: 1.5, 5: 1.5 };

let chestOpen = false;
let chestKey = null;
let chestSlots = null;

function getArmorPoints() {
  let sum = 0;
  for (const k of ARMOR_ORDER) { const s = armorSlots[k]; if (s.id > 0 && ITEMS[s.id] && ITEMS[s.id].armorPoints) sum += ITEMS[s.id].armorPoints; }
  return Math.min(20, sum);
}
function updateArmorHud() {
  const el = document.getElementById('armor-stat');
  if (el) el.textContent = `🛡 Броня ${getArmorPoints()} / 20`;
}
function reduceDamage(dmg) {
  const pts = getArmorPoints();
  const factor = 1 - Math.min(0.6, pts * 0.03);
  return Math.max(0, Math.floor(dmg * factor));
}
function isStackable(id) { return id > 0 && ITEMS[id].toolType === undefined && ITEMS[id].armor === undefined; }

function addItem(id, count = 1) {
  if (!id || count <= 0) return true;
  if (isStackable(id)) {
    for (let i = 0; i < inventory.length; i++) {
      if (inventory[i].id === id && inventory[i].count < 64) {
        const add = Math.min(64 - inventory[i].count, count);
        inventory[i].count += add; count -= add;
        if (count === 0) { renderUI(); return true; }
      }
    }
  }
  for (let i = 0; i < inventory.length; i++) {
    if (inventory[i].id === 0) { inventory[i].id = id; inventory[i].count = count; renderUI(); return true; }
  }
  return false;
}

const RECIPES = [
  { w: 1, h: 1, pattern: [5], out: { id: 8, count: 4 } },
  { w: 1, h: 2, pattern: [8, 8], out: { id: 12, count: 4 } },
  { w: 2, h: 2, pattern: [8, 8, 8, 8], out: { id: 10, count: 1 } },
  { w: 3, h: 3, pattern: [8,8,8,0,12,0,0,12,0], out: { id: 13, count: 1 } },
  { w: 2, h: 3, pattern: [8,8,8,12,0,12], out: { id: 14, count: 1 } },
  { w: 2, h: 3, pattern: [8,8,12,8,12,0], out: { id: 14, count: 1 } },
  { w: 1, h: 3, pattern: [8,12,12], out: { id: 15, count: 1 } },
  { w: 1, h: 3, pattern: [8,8,12], out: { id: 15, count: 1 } },
  { w: 3, h: 3, pattern: [11,11,11,0,12,0,0,12,0], out: { id: 16, count: 1 } },
  { w: 2, h: 3, pattern: [11,11,11,12,0,12], out: { id: 17, count: 1 } },
  { w: 2, h: 3, pattern: [11,11,12,11,12,0], out: { id: 17, count: 1 } },
  { w: 1, h: 3, pattern: [11,12,12], out: { id: 18, count: 1 } },
  { w: 1, h: 3, pattern: [11,11,12], out: { id: 18, count: 1 } },
  { w: 3, h: 3, pattern: [64,64,64,0,12,0,0,12,0], out: { id: 31, count: 1 } },
  { w: 2, h: 3, pattern: [64,64,64,12,0,12], out: { id: 32, count: 1 } },
  { w: 2, h: 3, pattern: [64,64,12,64,12,0], out: { id: 32, count: 1 } },
  { w: 1, h: 3, pattern: [64,12,12], out: { id: 33, count: 1 } },
  { w: 1, h: 3, pattern: [64,64,12], out: { id: 34, count: 1 } },
  { w: 2, h: 3, pattern: [64,64,0,12,0,12], out: { id: 35, count: 1 } },
  { w: 3, h: 3, pattern: [65,65,65,0,12,0,0,12,0], out: { id: 36, count: 1 } },
  { w: 2, h: 3, pattern: [65,65,65,12,0,12], out: { id: 37, count: 1 } },
  { w: 2, h: 3, pattern: [65,65,12,65,12,0], out: { id: 37, count: 1 } },
  { w: 1, h: 3, pattern: [65,12,12], out: { id: 38, count: 1 } },
  { w: 1, h: 3, pattern: [65,65,12], out: { id: 39, count: 1 } },
  { w: 2, h: 3, pattern: [65,65,0,12,0,12], out: { id: 40, count: 1 } },
  { w: 3, h: 3, pattern: [26,26,26,0,12,0,0,12,0], out: { id: 41, count: 1 } },
  { w: 2, h: 3, pattern: [26,26,26,12,0,12], out: { id: 42, count: 1 } },
  { w: 2, h: 3, pattern: [26,26,12,26,12,0], out: { id: 42, count: 1 } },
  { w: 1, h: 3, pattern: [26,12,12], out: { id: 43, count: 1 } },
  { w: 1, h: 3, pattern: [26,26,12], out: { id: 44, count: 1 } },
  { w: 2, h: 3, pattern: [26,26,0,12,0,12], out: { id: 45, count: 1 } },
  { w: 3, h: 3, pattern: [11,11,11,11,0,11,11,11,11], out: { id: 63, count: 1 } },
  { w: 3, h: 3, pattern: [8,8,8,8,0,8,8,8,8], out: { id: 62, count: 1 } }
];
function addArmorRecipes(mat, helm, chest, legs, boots) {
  RECIPES.push({ w: 3, h: 2, pattern: [mat, mat, mat, 0, mat, 0], out: { id: helm, count: 1 } });
  RECIPES.push({ w: 3, h: 3, pattern: [mat, 0, mat, mat, mat, mat, mat, mat, mat], out: { id: chest, count: 1 } });
  RECIPES.push({ w: 3, h: 3, pattern: [mat, mat, mat, mat, 0, mat, mat, 0, mat], out: { id: legs, count: 1 } });
  RECIPES.push({ w: 3, h: 2, pattern: [mat, 0, mat, mat, 0, mat], out: { id: boots, count: 1 } });
}
addArmorRecipes(8, 46, 47, 48, 49);
addArmorRecipes(64, 50, 51, 52, 53);
addArmorRecipes(65, 54, 55, 56, 57);
addArmorRecipes(26, 58, 59, 60, 61);

const seenPatterns = new Set();
const CLEAN_RECIPES = [];
for (const r of RECIPES) {
  const key = `${r.w}x${r.h}:` + r.pattern.join(',');
  if (seenPatterns.has(key)) continue;
  seenPatterns.add(key); CLEAN_RECIPES.push(r);
}
RECIPES.length = 0; RECIPES.push(...CLEAN_RECIPES);

function checkCraftRecipe() {
  const size = craftGridSize;
  let minX = size, maxX = -1, minY = size, maxY = -1;
  for (let y = 0; y < size; y++) for (let x = 0; x < size; x++) {
    if (craftSlots[y * size + x].id !== 0) {
      if (x < minX) minX = x; if (x > maxX) maxX = x;
      if (y < minY) minY = y; if (y > maxY) maxY = y;
    }
  }
  if (maxX === -1) { craftOutput = { id: 0, count: 0 }; return; }
  const w = maxX - minX + 1, h = maxY - minY + 1;
  const sub = [];
  for (let y = minY; y <= maxY; y++) for (let x = minX; x <= maxX; x++) sub.push(craftSlots[y * size + x].id);
  for (const r of RECIPES) {
    if (r.w === w && r.h === h && r.pattern.every((v, i) => v === sub[i])) { craftOutput = { ...r.out }; return; }
  }
  craftOutput = { id: 0, count: 0 };
}

function handleSlotClick(slot, button, isCraftGrid) {
  if (button === 0) {
    if (cursorItem.id === 0 && slot.id !== 0) { cursorItem = { ...slot }; slot.id = 0; slot.count = 0; }
    else if (cursorItem.id !== 0 && slot.id === 0) { slot.id = cursorItem.id; slot.count = cursorItem.count; cursorItem = { id: 0, count: 0 }; }
    else if (cursorItem.id !== 0 && slot.id !== 0) {
      if (cursorItem.id === slot.id && isStackable(slot.id)) {
        const space = 64 - slot.count; const move = Math.min(space, cursorItem.count);
        slot.count += move; cursorItem.count -= move; if (cursorItem.count <= 0) cursorItem = { id: 0, count: 0 };
      } else { const tmp = { ...slot }; slot.id = cursorItem.id; slot.count = cursorItem.count; cursorItem = tmp; }
    }
  } else if (button === 2) {
    if (cursorItem.id === 0 && slot.id !== 0) {
      const half = Math.ceil(slot.count / 2);
      cursorItem = { id: slot.id, count: half }; slot.count -= half; if (slot.count <= 0) slot.id = 0;
    } else if (cursorItem.id !== 0) {
      if (slot.id === 0) { slot.id = cursorItem.id; slot.count = 1; cursorItem.count--; if (cursorItem.count <= 0) cursorItem = { id: 0, count: 0 }; }
      else if (slot.id === cursorItem.id && isStackable(slot.id) && slot.count < 64) { slot.count++; cursorItem.count--; if (cursorItem.count <= 0) cursorItem = { id: 0, count: 0 }; }
    }
  }
  if (isCraftGrid) checkCraftRecipe();
  renderUI();
}
function handleArmorSlotClick(kind, button) {
  const slot = armorSlots[kind];
  if (button === 0 || button === 2) {
    if (cursorItem.id === 0 && slot.id !== 0) { cursorItem = { ...slot }; slot.id = 0; slot.count = 0; }
    else if (cursorItem.id !== 0 && ITEMS[cursorItem.id].armor === kind && slot.id === 0) {
      slot.id = cursorItem.id; slot.count = 1; cursorItem.count--; if (cursorItem.count <= 0) cursorItem = { id: 0, count: 0 };
    }
  }
  updateArmorHud(); renderUI();
}
function tryEquipArmorFromSlot(slot) {
  if (slot.id === 0) return false;
  const kind = ITEMS[slot.id].armor;
  if (!kind) return false;
  const target = armorSlots[kind];
  if (target.id !== 0) addItem(target.id, 1);
  target.id = slot.id; target.count = 1;
  slot.count--; if (slot.count <= 0) slot.id = 0;
  updateArmorHud(); renderUI(); return true;
}
function handleTrashClick() {
  if (cursorItem.id !== 0) { cursorItem = { id: 0, count: 0 }; renderUI(); showToast('Предмет удалён'); }
  else showToast('Возьми предмет в курсор и кликни по корзине');
}

function openCraftMenu(size) {
  isCraftOpen = true; craftGridSize = size;
  craftSlots = Array.from({ length: size * size }, () => ({ id: 0, count: 0 }));
  craftOutput = { id: 0, count: 0 };
  document.exitPointerLock();
  document.getElementById('inv-overlay').style.display = 'flex';
  document.getElementById('craft-title').textContent = size === 3 ? 'Верстак (3×3)' : 'Инвентарь и Крафт (2×2)';
  const gridEl = document.getElementById('craft-grid');
  gridEl.className = `craft-grid grid-${size}x${size}`;
  renderUI();
}
function closeCraftMenu() {
  if (cursorItem.id !== 0) { addItem(cursorItem.id, cursorItem.count); cursorItem = { id: 0, count: 0 }; }
  for (let i = 0; i < craftSlots.length; i++) {
    if (craftSlots[i].id !== 0) { addItem(craftSlots[i].id, craftSlots[i].count); craftSlots[i] = { id: 0, count: 0 }; }
  }
  craftOutput = { id: 0, count: 0 };
  isCraftOpen = false;
  document.getElementById('inv-overlay').style.display = 'none';
  updateCursorVisual();
  renderer.domElement.requestPointerLock();
}

function makeInvSlotCell(slot) {
  const cell = document.createElement('div'); cell.className = 'ui-slot';
  renderSlotContent(cell, slot.id, slot.count);
  cell.title = slot.id ? ITEMS[slot.id].name : 'Пусто';
  cell.onmousedown = e => {
    e.preventDefault();
    if (e.button === 2 && slot.id > 0 && ITEMS[slot.id].armor) { tryEquipArmorFromSlot(slot); return; }
    handleSlotClick(slot, e.button, false);
  };
  cell.oncontextmenu = e => e.preventDefault();
  return cell;
}
function renderContainerInv(gridId) {
  const el = document.getElementById(gridId); if (!el) return;
  el.innerHTML = '';
  for (let i = 0; i < 18; i++) el.appendChild(makeInvSlotCell(inventory[i]));
}

function openFurnaceMenu() {
  furnaceOpen = true; document.exitPointerLock();
  document.getElementById('furnace-overlay').style.display = 'flex';
  renderFurnaceUI();
}
function closeFurnaceMenu() {
  if (furnaceSlots.input.id !== 0) { addItem(furnaceSlots.input.id, furnaceSlots.input.count); furnaceSlots.input = { id: 0, count: 0 }; }
  if (furnaceSlots.fuel.id !== 0) { addItem(furnaceSlots.fuel.id, furnaceSlots.fuel.count); furnaceSlots.fuel = { id: 0, count: 0 }; }
  if (furnaceSlots.output.id !== 0) { addItem(furnaceSlots.output.id, furnaceSlots.output.count); furnaceSlots.output = { id: 0, count: 0 }; }
  furnaceOpen = false; furnaceProgress = 0;
  document.getElementById('furnace-overlay').style.display = 'none';
  renderer.domElement.requestPointerLock(); renderUI();
}
function renderFurnaceUI() {
  if (!furnaceOpen) return;
  renderSlotContent(document.getElementById('furnace-input'), furnaceSlots.input.id, furnaceSlots.input.count);
  renderSlotContent(document.getElementById('furnace-fuel'), furnaceSlots.fuel.id, furnaceSlots.fuel.count);
  renderSlotContent(document.getElementById('furnace-result'), furnaceSlots.output.id, furnaceSlots.output.count);
  const bar = document.getElementById('furnace-progress');
  if (bar) bar.style.width = Math.min(100, furnaceProgress * 100) + '%';
  renderContainerInv('furnace-inv-grid');
}
function handleFurnaceSlotClick(which, button) {
  const slot = furnaceSlots[which];
  if (button === 0) {
    if (cursorItem.id === 0 && slot.id !== 0) { cursorItem = { ...slot }; slot.id = 0; slot.count = 0; }
    else if (cursorItem.id !== 0 && slot.id === 0) {
      if (which === 'input' && !SMELT_RECIPES[cursorItem.id]) { showToast('Это не плавится'); return; }
      if (which === 'fuel' && !FUEL_VALUES[cursorItem.id]) { showToast('Это не топливо'); return; }
      if (which === 'output') { showToast('Сюда кладётся только результат'); return; }
      slot.id = cursorItem.id; slot.count = cursorItem.count; cursorItem = { id: 0, count: 0 };
    } else if (cursorItem.id !== 0 && slot.id !== 0) {
      if (cursorItem.id === slot.id && isStackable(slot.id)) {
        const space = 64 - slot.count; const move = Math.min(space, cursorItem.count);
        slot.count += move; cursorItem.count -= move; if (cursorItem.count <= 0) cursorItem = { id: 0, count: 0 };
      } else if (which !== 'output') { const tmp = { ...slot }; slot.id = cursorItem.id; slot.count = cursorItem.count; cursorItem = tmp; }
    }
  } else if (button === 2) {
    if (cursorItem.id === 0 && slot.id !== 0) {
      const half = Math.ceil(slot.count / 2);
      cursorItem = { id: slot.id, count: half }; slot.count -= half; if (slot.count <= 0) slot.id = 0;
    } else if (cursorItem.id !== 0 && slot.id === 0) {
      if (which === 'input' && !SMELT_RECIPES[cursorItem.id]) { showToast('Это не плавится'); return; }
      if (which === 'fuel' && !FUEL_VALUES[cursorItem.id]) { showToast('Это не топливо'); return; }
      if (which === 'output') { showToast('Сюда кладётся только результат'); return; }
      slot.id = cursorItem.id; slot.count = 1; cursorItem.count--; if (cursorItem.count <= 0) cursorItem = { id: 0, count: 0 };
    }
  }
  renderFurnaceUI(); updateCursorVisual();
}

function openChestMenu(x, y, z) {
  const key = `${x},${y},${z}`;
  let data = chests.get(key);
  if (!data) { data = { slots: randLoot(), looted: false }; chests.set(key, data); }
  chestOpen = true; chestKey = key; chestSlots = data.slots;
  document.exitPointerLock();
  document.getElementById('chest-overlay').style.display = 'flex';
  renderChestUI();
}
function closeChestMenu() {
  chestOpen = false; chestKey = null; chestSlots = null;
  document.getElementById('chest-overlay').style.display = 'none';
  renderer.domElement.requestPointerLock(); renderUI();
}
function renderChestUI() {
  if (!chestOpen || !chestSlots) return;
  const grid = document.getElementById('chest-grid'); grid.innerHTML = '';
  for (let i = 0; i < chestSlots.length; i++) {
    const cell = document.createElement('div'); cell.className = 'ui-slot';
    const s = chestSlots[i];
    renderSlotContent(cell, s.id, s.count);
    cell.title = s.id ? ITEMS[s.id].name : '';
    cell.onmousedown = e => { e.preventDefault(); handleChestSlotClick(i, e.button); };
    cell.oncontextmenu = e => e.preventDefault();
    grid.appendChild(cell);
  }
  renderContainerInv('chest-inv-grid');
}
function handleChestSlotClick(idx, button) {
  const s = chestSlots[idx];
  if (button === 0) {
    if (cursorItem.id === 0 && s.id !== 0) { cursorItem = { ...s }; s.id = 0; s.count = 0; }
    else if (cursorItem.id !== 0 && s.id === 0) { s.id = cursorItem.id; s.count = cursorItem.count; cursorItem = { id: 0, count: 0 }; }
    else if (cursorItem.id !== 0 && s.id !== 0) {
      if (cursorItem.id === s.id && isStackable(s.id)) {
        const space = 64 - s.count; const move = Math.min(space, cursorItem.count);
        s.count += move; cursorItem.count -= move; if (cursorItem.count <= 0) cursorItem = { id: 0, count: 0 };
      } else { const tmp = { ...s }; s.id = cursorItem.id; s.count = cursorItem.count; cursorItem = tmp; }
    }
  } else if (button === 2) {
    if (cursorItem.id === 0 && s.id !== 0) {
      const half = Math.ceil(s.count / 2);
      cursorItem = { id: s.id, count: half }; s.count -= half; if (s.count <= 0) { s.id = 0; s.count = 0; }
    } else if (cursorItem.id !== 0) {
      if (s.id === 0) { s.id = cursorItem.id; s.count = 1; cursorItem.count--; if (cursorItem.count <= 0) cursorItem = { id: 0, count: 0 }; }
      else if (s.id === cursorItem.id && isStackable(s.id) && s.count < 64) { s.count++; cursorItem.count--; if (cursorItem.count <= 0) cursorItem = { id: 0, count: 0 }; }
    }
  }
  const anyLeft = chestSlots.some(sl => sl.id !== 0);
  const data = chests.get(chestKey);
  if (data) data.looted = !anyLeft;
  renderChestUI(); updateCursorVisual();
}

function renderSlotContent(el, id, count) {
  el.innerHTML = '';
  if (id > 0 && count > 0) {
    const img = document.createElement('img'); img.src = itemIcons[id]; el.appendChild(img);
    if (count > 1) { const span = document.createElement('span'); span.className = 'count'; span.textContent = count; el.appendChild(span); }
  }
}
function updateCursorVisual() {
  const cEl = document.getElementById('cursor-item');
  if (cursorItem.id > 0 && cursorItem.count > 0 && (isCraftOpen || furnaceOpen || chestOpen)) { cEl.style.display = 'block'; renderSlotContent(cEl, cursorItem.id, cursorItem.count); }
  else cEl.style.display = 'none';
}
window.addEventListener('mousemove', e => {
  const cEl = document.getElementById('cursor-item');
  cEl.style.left = e.clientX + 'px'; cEl.style.top = e.clientY + 'px';
});

function renderCreativePanel() {
  const panel = document.getElementById('creative-panel'); const grid = document.getElementById('creative-grid');
  if (!creative) { panel.style.display = 'none'; return; }
  panel.style.display = 'flex'; grid.innerHTML = '';
  for (let id = 1; id <= 66; id++) {
    if (!ITEMS[id]) continue;
    const cell = document.createElement('div'); cell.className = 'ui-slot'; cell.title = ITEMS[id].name;
    if (itemIcons[id]) { const img = document.createElement('img'); img.src = itemIcons[id]; cell.appendChild(img); }
    cell.onmousedown = e => {
      e.preventDefault();
      const give = 64;
      if (cursorItem.id === 0) cursorItem = { id, count: Math.min(give, 64) };
      else if (cursorItem.id === id && isStackable(id) && cursorItem.count < 64) cursorItem.count = Math.min(64, cursorItem.count + give);
      else addItem(id, give);
      renderUI();
    };
    cell.oncontextmenu = e => e.preventDefault();
    grid.appendChild(cell);
  }
}
function renderArmorPanel() {
  const wrap = document.getElementById('armor-slots'); wrap.innerHTML = '';
  for (const kind of ARMOR_ORDER) {
    const s = armorSlots[kind];
    const cell = document.createElement('div'); cell.className = 'ui-slot';
    cell.title = s.id ? ITEMS[s.id].name : 'Пусто (' + kind + ')';
    renderSlotContent(cell, s.id, s.count);
    cell.onmousedown = e => { e.preventDefault(); handleArmorSlotClick(kind, e.button); };
    cell.oncontextmenu = e => e.preventDefault();
    wrap.appendChild(cell);
  }
}
function renderTrashPanel() {
  const panel = document.getElementById('trash-panel'); const slot = document.getElementById('trash-slot');
  if (!creative) { panel.classList.remove('visible'); return; }
  panel.classList.add('visible');
  if (cursorItem.id !== 0) { slot.classList.add('has-item'); slot.title = 'Удалить: ' + ITEMS[cursorItem.id].name; }
  else { slot.classList.remove('has-item'); slot.title = 'Корзина (возьми предмет в курсор)'; }
}

let _lastHotbarSig = '';
function renderUI() {
  updateCursorVisual(); updateArmorHud();
  let sig = selectedSlot + '|';
  for (let i = 0; i < 9; i++) sig += inventory[i].id + ':' + inventory[i].count + ',';
  if (sig !== _lastHotbarSig) {
    _lastHotbarSig = sig;
    const hotbar = document.getElementById('hotbar'); hotbar.innerHTML = '';
    for (let i = 0; i < 9; i++) {
      const s = document.createElement('div');
      s.className = 'slot' + (i === selectedSlot ? ' active' : '');
      renderSlotContent(s, inventory[i].id, inventory[i].count);
      const hint = document.createElement('span'); hint.className = 'key-hint'; hint.textContent = i + 1;
      s.appendChild(hint); hotbar.appendChild(s);
    }
    const held = inventory[selectedSlot];
    document.getElementById('held-name').textContent = held.id ? ITEMS[held.id].name : '';
  }
  renderCreativePanel();
  if (isCraftOpen) {
    renderArmorPanel(); renderTrashPanel();
    const gridEl = document.getElementById('craft-grid'); gridEl.innerHTML = '';
    for (let i = 0; i < craftSlots.length; i++) {
      const cell = document.createElement('div'); cell.className = 'ui-slot';
      renderSlotContent(cell, craftSlots[i].id, craftSlots[i].count);
      cell.title = craftSlots[i].id ? ITEMS[craftSlots[i].id].name : '';
      cell.onmousedown = e => { e.preventDefault(); handleSlotClick(craftSlots[i], e.button, true); };
      cell.oncontextmenu = e => e.preventDefault();
      gridEl.appendChild(cell);
    }
    const resEl = document.getElementById('craft-result');
    renderSlotContent(resEl, craftOutput.id, craftOutput.count);
    resEl.title = craftOutput.id ? `Скрафтить: ${ITEMS[craftOutput.id].name}` : '';
    resEl.onmousedown = e => {
      e.preventDefault(); if (craftOutput.id === 0) return;
      const canTakeToCursor = cursorItem.id === 0 || (cursorItem.id === craftOutput.id && isStackable(craftOutput.id) && cursorItem.count + craftOutput.count <= 64);
      if (canTakeToCursor) {
        if (cursorItem.id === 0) cursorItem = { ...craftOutput }; else cursorItem.count += craftOutput.count;
        for (let i = 0; i < craftSlots.length; i++) { if (craftSlots[i].id !== 0) { craftSlots[i].count--; if (craftSlots[i].count <= 0) craftSlots[i].id = 0; } }
        checkCraftRecipe(); renderUI();
      }
    };
    resEl.oncontextmenu = e => e.preventDefault();
    const invEl = document.getElementById('inv-grid'); invEl.innerHTML = '';
    for (let i = 0; i < 18; i++) invEl.appendChild(makeInvSlotCell(inventory[i]));
  }
  if (furnaceOpen) renderFurnaceUI();
  if (chestOpen) renderChestUI();
}

const player = {
  pos: new THREE.Vector3(64, SURFACE_BASE + 4, 64),
  vel: new THREE.Vector3(0, 0, 0),
  yaw: 0, pitch: 0,
  onGround: false, fly: false,
  hp: 20, food: 20, oxygen: 10,
  highestY: SURFACE_BASE + 4
};

const keys = {};
let isLocked = false;
let isMining = false;
let mineTarget = null;
let mineProgress = 0;
let worldTime = 0;
let frameCount = 0;
let _lastDayFactor = -1;
const _forward = new THREE.Vector3();
const _right = new THREE.Vector3();
const _move = new THREE.Vector3();
const _next = new THREE.Vector3();

function showToast(msg) {
  const t = document.getElementById('toast');
  t.textContent = msg; t.style.opacity = 1;
  clearTimeout(t._timer);
  t._timer = setTimeout(() => t.style.opacity = 0, 2200);
}

// ---------- МЕНЮ-КНОПКИ ----------
function hideAllMenus() {
  document.getElementById('pause-screen').style.display = 'none';
  document.getElementById('controls-overlay').style.display = 'none';
  document.getElementById('about-overlay').style.display = 'none';
}
function updateCreativeBtn() {
  const btn = document.getElementById('menu-creative-btn');
  btn.textContent = creative ? '🎨 Режим: Креатив' : '🎨 Режим: Выживание';
  btn.classList.toggle('active', creative);
}
document.getElementById('start-btn').onclick = () => {
  hideAllMenus();
  try {
    const p = renderer.domElement.requestPointerLock();
    if (p && p.catch) p.catch(() => showToast('Нажмите ещё раз'));
  } catch (err) {}
};
document.getElementById('menu-new-btn').onclick = () => {
  generateWorld();
  player.pos.set(64, SURFACE_BASE + 4, 64);
  showToast('Создан новый мир!');
};
document.getElementById('menu-save-btn').onclick = () => { saveGame(); showToast('Мир сохранён!'); };
document.getElementById('menu-load-btn').onclick = () => { loadGame(); };
document.getElementById('menu-creative-btn').onclick = () => {
  setCreative(!creative);
  updateCreativeBtn();
};
document.getElementById('menu-controls-btn').onclick = () => {
  document.getElementById('controls-overlay').style.display = 'flex';
};
document.getElementById('menu-about-btn').onclick = () => {
  document.getElementById('about-overlay').style.display = 'flex';
};
document.getElementById('close-controls-btn').onclick = () => {
  document.getElementById('controls-overlay').style.display = 'none';
};
document.getElementById('close-about-btn').onclick = () => {
  document.getElementById('about-overlay').style.display = 'none';
};

document.getElementById('close-inv-btn').onclick = closeCraftMenu;
document.getElementById('trash-slot').onclick = handleTrashClick;
document.getElementById('close-furnace-btn').onclick = closeFurnaceMenu;
document.getElementById('close-chest-btn').onclick = closeChestMenu;

document.addEventListener('pointerlockchange', () => {
  isLocked = document.pointerLockElement === renderer.domElement;
  if (!isLocked && !isCraftOpen && !furnaceOpen && !chestOpen) {
    document.getElementById('pause-screen').style.display = 'flex';
    updateCreativeBtn();
  } else {
    document.getElementById('pause-screen').style.display = 'none';
  }
});
document.addEventListener('mousemove', e => {
  if (!isLocked) return;
  player.yaw -= e.movementX * 0.0022;
  player.pitch = Math.max(-Math.PI/2 + 0.01, Math.min(Math.PI/2 - 0.01, player.pitch - e.movementY * 0.0022));
});
window.addEventListener('wheel', e => {
  if (isCraftOpen || furnaceOpen || chestOpen) return;
  if (e.deltaY > 0) selectedSlot = (selectedSlot + 1) % 9;
  else if (e.deltaY < 0) selectedSlot = (selectedSlot + 8) % 9;
  renderUI();
}, { passive: true });

// секрет остаётся рабочим (подсказки в меню нет)
let seqBuffer = [];
const SEQ_CREATIVE = ['Digit1', 'Digit2', 'Digit3', 'Digit5'];
const SEQ_SURVIVAL = ['Digit5', 'Digit3', 'Digit2', 'Digit1'];

function setCreative(on) {
  creative = on;
  if (on) { player.fly = true; player.vel.y = 0; document.getElementById('mode-label').textContent = 'Креатив'; showToast('РЕЖИМ КРЕАТИВА ВКЛЮЧЁН'); }
  else { player.fly = false; document.getElementById('mode-label').textContent = 'Выживание'; showToast('РЕЖИМ ВЫЖИВАНИЯ'); }
  updateCreativeBtn();
  if (isCraftOpen) renderUI();
}

function dropHeld(all) {
  if (creative) { showToast('В креативе предметы не выбрасываются'); return; }
  const slot = inventory[selectedSlot];
  if (slot.id === 0) return;
  const count = all ? slot.count : 1;
  dropFromPlayer(slot.id, count);
  slot.count -= count;
  if (slot.count <= 0) { slot.id = 0; slot.count = 0; }
  renderUI();
}

document.addEventListener('keydown', e => {
  keys[e.code] = true;
  if (e.code.startsWith('Digit')) {
    seqBuffer.push(e.code);
    if (seqBuffer.length > 4) seqBuffer.shift();
    if (seqBuffer.length === 4) {
      const joined = seqBuffer.join(',');
      if (joined === SEQ_CREATIVE.join(',')) { setCreative(true); seqBuffer = []; }
      else if (joined === SEQ_SURVIVAL.join(',')) { setCreative(false); seqBuffer = []; }
    }
  }
  if (e.code === 'KeyE') {
    if (isCraftOpen) closeCraftMenu();
    else if (furnaceOpen) closeFurnaceMenu();
    else if (chestOpen) closeChestMenu();
    else if (isLocked) openCraftMenu(2);
  }
  if (!isLocked) return;
  if (e.code.startsWith('Digit')) { const n = parseInt(e.code.replace('Digit', '')) - 1; if (n >= 0 && n < 9) { selectedSlot = n; renderUI(); } }
  if (e.code === 'KeyQ') { e.preventDefault(); dropHeld(e.shiftKey); }
  if (e.code === 'KeyF') {
    player.fly = !player.fly; player.vel.y = 0;
    if (creative) showToast(player.fly ? 'Полёт включён' : 'Полёт выключен');
    else { document.getElementById('mode-label').textContent = player.fly ? 'Полёт' : 'Выживание'; showToast(player.fly ? 'Режим полёта включён' : 'Режим выживания'); }
  }
  if (e.code === 'KeyK') saveGame();
  if (e.code === 'KeyL') loadGame();
  if (e.code === 'KeyN') { generateWorld(); player.pos.set(64, SURFACE_BASE + 4, 64); showToast('Создан новый мир!'); }
});
document.addEventListener('keyup', e => { keys[e.code] = false; });

const raycaster = new THREE.Raycaster();
raycaster.far = 6;
function getLookTarget() {
  raycaster.setFromCamera(new THREE.Vector2(0, 0), camera);
  const hits = raycaster.intersectObjects(meshList);
  for (const hit of hits) {
    const { x, y, z } = hit.object.userData;
    if (getBlock(x, y, z) !== 7) return hit;
  }
  return null;
}

document.addEventListener('mousedown', e => {
  if (!isLocked) return;
  if (e.button === 0) {
    isMining = true; mineProgress = 0;
    if (creative) { const hit = getLookTarget(); if (hit) { const { x, y, z } = hit.object.userData; setBlock(x, y, z, 0, true); } }
  } else if (e.button === 2) {
    const hit = getLookTarget();
    const held = inventory[selectedSlot];
    if (hit) {
      const { x, y, z } = hit.object.userData;
      const bid = getBlock(x, y, z);
      if (bid === 10) { openCraftMenu(3); return; }
      if (bid === 63) { openFurnaceMenu(); return; }
      if (bid === 62) { openChestMenu(x, y, z); return; }
    }
    if (held.id === 9 && player.food < 20 && !creative) {
      player.food = Math.min(20, player.food + 5);
      held.count--; if (held.count <= 0) held.id = 0;
      renderUI(); showToast('Вы съели яблоко (+5 голода)'); return;
    }
    if (held.id > 0 && ITEMS[held.id].armor && !hit) { tryEquipArmorFromSlot(held); return; }
    if (hit && held.id > 0 && ITEMS[held.id].block) {
      const { x, y, z } = hit.object.userData;
      const n = hit.face.normal;
      const nx = x + Math.round(n.x), ny = y + Math.round(n.y), nz = z + Math.round(n.z);
      const px = Math.floor(player.pos.x), pz = Math.floor(player.pos.z);
      const pyFoot = Math.floor(player.pos.y - 1.5), pyHead = Math.floor(player.pos.y);
      if (!(nx === px && nz === pz && (ny === pyFoot || ny === pyHead))) {
        setBlock(nx, ny, nz, held.id, true, 0);
        if (!creative) { held.count--; if (held.count <= 0) held.id = 0; renderUI(); }
      }
    }
  }
});
document.addEventListener('mouseup', e => {
  if (e.button === 0) { isMining = false; mineProgress = 0; document.getElementById('break-bar-wrap').style.display = 'none'; }
});

function saveGame() {
  const data = { world: Array.from(world), inventory, armorSlots, pos: { x: player.pos.x, y: player.pos.y, z: player.pos.z }, hp: player.hp, food: player.food, creative };
  localStorage.setItem(SAVE_KEY, JSON.stringify(data));
  showToast('Мир сохранён!');
}
function loadGame() {
  const raw = localStorage.getItem(SAVE_KEY);
  if (!raw) { showToast('Нет сохранённого мира'); return; }
  const data = JSON.parse(raw);
  if (!data.world || data.world.length !== WORLD_SIZE * WORLD_HEIGHT * WORLD_SIZE) { showToast('Сохранение несовместимо с новой версией'); return; }
  world.set(data.world); activeWater.clear();
  for (let i = 0; i < 18; i++) inventory[i] = data.inventory[i] || { id: 0, count: 0 };
  if (data.armorSlots) for (const k of ARMOR_ORDER) armorSlots[k] = data.armorSlots[k] || { id: 0, count: 0 };
  player.pos.set(data.pos.x, data.pos.y, data.pos.z);
  player.hp = data.hp ?? 20; player.food = data.food ?? 20;
  creative = data.creative ?? false;
  document.getElementById('mode-label').textContent = creative ? 'Креатив' : 'Выживание';
  updateCreativeBtn();
  rebuildAllVisuals(); initChests(); renderUI(); showToast('Сохранение загружено!');
}

function isSolid(x, y, z) {
  const b = getBlock(Math.floor(x), Math.floor(y), Math.floor(z));
  return b !== 0 && b !== 7;
}
function checkCollision(pos) {
  const r = 0.28;
  const x0 = pos.x - r, x1 = pos.x + r;
  const z0 = pos.z - r, z1 = pos.z + r;
  const y0 = pos.y - 1.5, y1 = pos.y - 0.7, y2 = pos.y + 0.15;
  if (isSolid(x0, y0, z0)) return true; if (isSolid(x1, y0, z0)) return true;
  if (isSolid(x0, y0, z1)) return true; if (isSolid(x1, y0, z1)) return true;
  if (isSolid(x0, y1, z0)) return true; if (isSolid(x1, y1, z0)) return true;
  if (isSolid(x0, y1, z1)) return true; if (isSolid(x1, y1, z1)) return true;
  if (isSolid(x0, y2, z0)) return true; if (isSolid(x1, y2, z0)) return true;
  if (isSolid(x0, y2, z1)) return true; if (isSolid(x1, y2, z1)) return true;
  return false;
}

let lastTime = performance.now();
let survivalTimer = 0;
let waterTimer = 0;

function updateFurnace(dt) {
  if (!furnaceOpen) return;
  const inSlot = furnaceSlots.input;
  const fuelSlot = furnaceSlots.fuel;
  const outSlot = furnaceSlots.output;
  const recipe = SMELT_RECIPES[inSlot.id];

  if (!recipe) { furnaceProgress = 0; renderFurnaceUI(); return; }
  if (furnaceBurnTime <= 0 && fuelSlot.id !== 0 && FUEL_VALUES[fuelSlot.id]) {
    furnaceBurnTime = FUEL_VALUES[fuelSlot.id];
    fuelSlot.count--;
    if (fuelSlot.count <= 0) { fuelSlot.id = 0; fuelSlot.count = 0; }
  }
  if (furnaceBurnTime <= 0) { renderFurnaceUI(); return; }
  if (outSlot.id !== 0 && (outSlot.id !== recipe || outSlot.count >= 64)) { renderFurnaceUI(); return; }

  furnaceProgress += dt / 3.0;
  if (furnaceProgress >= 1) {
    furnaceProgress = 0;
    inSlot.count--;
    if (inSlot.count <= 0) { inSlot.id = 0; inSlot.count = 0; }
    if (outSlot.id === 0) { outSlot.id = recipe; outSlot.count = 1; }
    else outSlot.count++;
    furnaceBurnTime -= 1;
  }
  renderFurnaceUI();
}

function animate(now) {
  requestAnimationFrame(animate);
  frameCount++;
  const dt = Math.min(0.05, (now - lastTime) / 1000);
  lastTime = now;

  if (furnaceOpen) updateFurnace(dt);

  if (isLocked) {
    camera.rotation.order = 'YXZ'; camera.rotation.y = player.yaw; camera.rotation.x = player.pitch;
    _forward.set(-Math.sin(player.yaw), 0, -Math.cos(player.yaw));
    _right.set(Math.cos(player.yaw), 0, -Math.sin(player.yaw));
    _move.set(0, 0, 0);
    if (keys['KeyW']) _move.add(_forward);
    if (keys['KeyS']) _move.sub(_forward);
    if (keys['KeyD']) _move.add(_right);
    if (keys['KeyA']) _move.sub(_right);
    if (_move.lengthSq() > 0) _move.normalize();

    const inWater = getBlock(Math.floor(player.pos.x), Math.floor(player.pos.y - 1.2), Math.floor(player.pos.z)) === 7;
    const speed = player.fly ? 12 : (inWater ? 3.2 : 5.2);
    player.vel.x = _move.x * speed;
    player.vel.z = _move.z * speed;

    if (player.fly) {
      player.vel.y = 0;
      if (keys['Space']) player.vel.y = 8;
      if (keys['ShiftLeft']) player.vel.y = -8;
    } else if (inWater) {
      player.vel.y -= 6 * dt; if (keys['Space']) player.vel.y = 4.2; player.vel.y = Math.max(-3, player.vel.y);
    } else {
      player.vel.y -= 22 * dt;
      if (keys['Space'] && player.onGround) { player.vel.y = 7.8; player.onGround = false; }
    }

    _next.copy(player.pos); _next.x += player.vel.x * dt; if (!checkCollision(_next)) player.pos.x = _next.x;
    _next.copy(player.pos); _next.z += player.vel.z * dt; if (!checkCollision(_next)) player.pos.z = _next.z;
    _next.copy(player.pos); _next.y += player.vel.y * dt;
    if (!checkCollision(_next)) {
      player.pos.y = _next.y; player.onGround = false;
      if (player.pos.y > player.highestY) player.highestY = player.pos.y;
    } else {
      if (player.vel.y < 0) {
        if (!player.fly && !inWater && !creative) {
          const fallDist = player.highestY - player.pos.y;
          if (fallDist > 3.5) player.hp = Math.max(0, player.hp - reduceDamage(Math.floor(fallDist - 3)));
        }
        player.onGround = true; player.highestY = player.pos.y;
      }
      player.vel.y = 0;
    }

    camera.position.copy(player.pos);
    waterTimer += dt;
    if (waterTimer >= 0.25) { waterTimer = 0; stepWaterFlow(); }
    updateDrops(dt);

    if (isMining && !creative) {
      const hit = getLookTarget();
      const barWrap = document.getElementById('break-bar-wrap');
      const bar = document.getElementById('break-bar');
      if (hit) {
        const { x, y, z } = hit.object.userData;
        const key = `${x},${y},${z}`;
        if (mineTarget !== key) { mineTarget = key; mineProgress = 0; }
        const blockInfo = ITEMS[getBlock(x, y, z)];
        const heldInfo = ITEMS[inventory[selectedSlot].id];
        const hasRightTool = heldInfo && heldInfo.toolType && heldInfo.toolType === blockInfo.tool;
        let mult = 1; if (hasRightTool) mult = heldInfo.speed; else if (blockInfo.requireTool) mult = 0.25;
        mineProgress += (dt * mult) / (blockInfo.hardness || 1);
        barWrap.style.display = 'block';
        bar.style.background = (blockInfo.requireTool && !hasRightTool) ? '#d9534f' : '#4caf50';
        bar.style.width = Math.min(100, mineProgress * 100) + '%';
        if (mineProgress >= 1) {
          const bId = getBlock(x, y, z); const info = ITEMS[bId];
          const canDrop = !info.requireTool || hasRightTool;
          if (info.drop && canDrop) { if (!info.dropChance || Math.random() < info.dropChance) addItem(info.drop, 1); }
          else if (info.requireTool && !hasRightTool) showToast('Нужна кирка, чтобы добыть этот блок!');
          if (bId === 62) chests.delete(key);
          setBlock(x, y, z, 0, true);
          mineProgress = 0; barWrap.style.display = 'none';
        }
      } else { mineProgress = 0; barWrap.style.display = 'none'; }
    }

    if (isMining && creative && frameCount % 6 === 0) {
      const hit = getLookTarget(); if (hit) { const { x, y, z } = hit.object.userData; if (world[idx(x,y,z)] === 62) chests.delete(`${x},${y},${z}`); setBlock(x, y, z, 0, true); }
    }

    survivalTimer += dt;
    if (survivalTimer >= 1) {
      survivalTimer = 0;
      if (!creative) {
        const headInWater = getBlock(Math.floor(player.pos.x), Math.floor(player.pos.y), Math.floor(player.pos.z)) === 7;
        if (headInWater && !player.fly) { player.oxygen = Math.max(0, player.oxygen - 1); if (player.oxygen === 0) player.hp = Math.max(0, player.hp - 2); }
        else player.oxygen = Math.min(10, player.oxygen + 2);
        if (!player.fly && Math.random() < 0.06 && player.food > 0) player.food--;
        if (player.food === 0 && !player.fly) player.hp = Math.max(0, player.hp - 1);
        if (player.food >= 18 && player.hp < 20) player.hp++;
      }
      if (player.hp <= 0) { player.hp = 20; player.food = 20; player.oxygen = 10; player.pos.set(64, SURFACE_BASE + 4, 64); showToast('Вы погибли и возродились!'); }
      document.getElementById('oxy-stat').textContent = `🫧 Кислород ${player.oxygen} / 10`;
      document.getElementById('hp-stat').textContent = `❤ ХП ${player.hp} / 20`;
      document.getElementById('food-stat').textContent = `🍗 Голод ${player.food} / 20`;
      updateArmorHud();
    }

    worldTime += dt * 0.03;
    const dayFactor = (Math.sin(worldTime) + 1) / 2;
    if (Math.abs(dayFactor - _lastDayFactor) > 0.01) {
      _lastDayFactor = dayFactor;
      const sky = SKY_NIGHT.clone().lerp(SKY_DAY, dayFactor);
      scene.background = sky; scene.fog.color = sky;
      ambientLight.intensity = 0.25 + dayFactor * 0.45;
      sunLight.intensity = dayFactor * 0.75;
      document.getElementById('time-label').textContent = dayFactor > 0.35 ? 'День' : 'Ночь';
    }
    document.getElementById('coords-label').textContent = `${Math.floor(player.pos.x)}, ${Math.floor(player.pos.y)}, ${Math.floor(player.pos.z)}`;
  }

  renderer.render(scene, camera);
}

window.addEventListener('resize', () => {
  camera.aspect = window.innerWidth / window.innerHeight;
  camera.updateProjectionMatrix();
  renderer.setSize(window.innerWidth, window.innerHeight);
});

document.getElementById('furnace-input').addEventListener('mousedown', e => { e.preventDefault(); handleFurnaceSlotClick('input', e.button); });
document.getElementById('furnace-fuel').addEventListener('mousedown', e => { e.preventDefault(); handleFurnaceSlotClick('fuel', e.button); });
document.getElementById('furnace-result').addEventListener('mousedown', e => { e.preventDefault(); handleFurnaceSlotClick('output', e.button); });
document.getElementById('furnace-overlay').addEventListener('contextmenu', e => e.preventDefault());

generateAssets();
generateWorld();
addItem(9, 3);
addItem(7, 5);
renderUI();
updateCreativeBtn();
requestAnimationFrame(animate);
</script>
</body>
</html>
