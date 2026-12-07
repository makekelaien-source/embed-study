/* Teacher's illustrative plant for the offline lab. Angles are degrees.
   Two independent small-angle axes, no backlash, gravity dynamics or noise. */
(() => {
  "use strict";

  const sensorPeriod = 0.01;
  const controlPeriod = 0.02;
  const maxAngle = 15;
  const staleAfter = 0.1;
  const commandSpeed = 32; // degrees per second
  const jointSpeed = 48;
  const gain = 4;
  const epsilon = 1e-9;
  const angleInputs = new Set(["knobPitch", "knobRoll", "basePitch", "baseRoll"]);
  const modes = new Set(["single", "dual", "auto"]);

  function clampAngle(value) {
    return Math.max(-maxAngle, Math.min(maxAngle, value));
  }

  function approach(current, target, maxChange) {
    const difference = target - current;
    return current + Math.max(-maxChange, Math.min(maxChange, difference));
  }

  function create() {
    const state = {};
    let ticks = 0;
    let lastReading = 0;

    function reset() {
      ticks = 0;
      lastReading = 0;
      Object.assign(state, {
        time: 0, mode: "single", imuLive: true, fault: false, sampleAge: 0,
        knobPitch: 0, knobRoll: 0, basePitch: 0, baseRoll: 0,
        goalPitch: 0, goalRoll: 0, commandPitch: 0, commandRoll: 0,
        jointPitch: 0, jointRoll: 0, trayPitch: 0, trayRoll: 0,
        imuPitch: 0, imuRoll: 0
      });
      return state;
    }

    function pose() {
      state.trayPitch = state.basePitch + state.jointPitch;
      state.trayRoll = state.baseRoll + state.jointRoll;
    }

    function sample(time) {
      lastReading = time;
      state.imuPitch = state.trayPitch;
      state.imuRoll = state.trayRoll;
    }

    function goals() {
      state.goalPitch = state.mode === "auto" ? 0 : state.knobPitch;
      state.goalRoll = state.mode === "dual" ? state.knobRoll : 0;
    }

    function setMode(mode) {
      if (!modes.has(mode)) return false;
      if (mode === "auto" && state.mode !== "auto" && !state.imuLive) return false;
      state.mode = mode;
      goals();
      return true;
    }

    function setInput(name, value) {
      if (name === "imuLive" && typeof value === "boolean") {
        if (!state.imuLive && value) {
          sample(state.time);
          state.sampleAge = 0;
        }
        state.imuLive = value;
        return true;
      }
      if (!angleInputs.has(name) || !Number.isFinite(value)) return false;
      state[name] = clampAngle(value);
      goals();
      pose();
      return true;
    }

    function restart() {
      if (!state.imuLive) return false;
      state.fault = false;
      // Resume from current joints rather than the target before the fault.
      state.commandPitch = state.jointPitch;
      state.commandRoll = state.jointRoll;
      return true;
    }

    function control(time) {
      if (state.mode === "auto" && time - lastReading + epsilon >= staleAfter) {
        state.fault = true;
      }
      if (state.fault) return;
      let pitch = state.goalPitch;
      let roll = state.goalRoll;
      if (state.mode === "auto") {
        pitch = clampAngle(state.commandPitch - state.imuPitch * gain * controlPeriod);
        roll = clampAngle(state.commandRoll - state.imuRoll * gain * controlPeriod);
      }
      state.commandPitch = approach(state.commandPitch, pitch, commandSpeed * controlPeriod);
      state.commandRoll = approach(state.commandRoll, roll, commandSpeed * controlPeriod);
    }

    function step(seconds) {
      if (!Number.isFinite(seconds) || seconds <= 0) return state;
      // A suspended tab does not replay unbounded wall-clock time on resume.
      const end = state.time + Math.min(seconds, 30);
      while ((ticks + 1) * sensorPeriod <= end + epsilon) {
        ticks += 1;
        const time = ticks * sensorPeriod;
        if (!state.fault) {
          state.jointPitch = approach(state.jointPitch, state.commandPitch, jointSpeed * sensorPeriod);
          state.jointRoll = approach(state.jointRoll, state.commandRoll, jointSpeed * sensorPeriod);
        }
        pose();
        if (state.imuLive) sample(time);
        if (ticks % 2 === 0) control(time);
      }
      state.time = end;
      state.sampleAge = Math.max(0, (end - lastReading) * 1000);
      return state;
    }

    reset();
    return {state, step, setInput, setMode, restart, reset};
  }

  window.PlatformSim = Object.freeze({create});
})();
