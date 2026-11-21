import test from 'node:test';
import assert from 'node:assert/strict';
import { validateMapDiagnostics } from '../src/validate.js';

const good = {
  mapName: 'de_cbble',
  frameNumber: 12,
  timestamp: 345,
  imageSize: 1024,
  transform: {
    x: { scale: 0.0002, offset: 0.7 },
    y: { scale: -0.0002, offset: 0.5 }
  },
  transformSource: { x: 'overview', y: 'live-freeze-spawns' },
  overview: {
    posX: -3600,
    posY: 2700,
    scale: 4.7,
    imageSize: 1024,
    tSpawn: { x: 0.46, y: 0.16 },
    ctSpawn: { x: 0.26, y: 0.82 }
  },
  minimapBounds: {
    valid: true,
    mins: { x: -3500, y: -2100, z: -256 },
    maxs: { x: 1200, y: 2700, z: 672 }
  },
  spawnClusters: { t: { x: -800, y: 2300 }, ct: { x: -2200, y: -1400 } },
  players: [{
    entityId: 7,
    team: 2,
    isAlive: true,
    isLocalPlayer: false,
    world: { x: -800, y: 2300, z: 0 },
    projected: { x: 0.54, y: 0.04 },
    imagePixel: { x: 553, y: 41 },
    display: { x: 54, y: 4 },
    screen: { x: 0.5, y: 0.5 },
    screenVisible: true,
    outsideImage: false
  }]
};

test('accepts map projection diagnostics', () => {
  assert.equal(validateMapDiagnostics(good), null);
});

test('rejects invalid projected coordinates', () => {
  assert.equal(validateMapDiagnostics({
    ...good,
    players: [{ ...good.players[0], projected: { x: NaN, y: 0.5 } }]
  }), 'invalid map diagnostics player');
});

test('rejects unsafe map names', () => {
  assert.equal(validateMapDiagnostics({ ...good, mapName: '../de_cbble' }), 'invalid map diagnostics mapName');
});
