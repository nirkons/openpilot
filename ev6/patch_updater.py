#!/usr/bin/env python3
"""Fail-closed software-updater patch; independent of steering and firmware."""
import argparse
import ast
from pathlib import Path

REPLACEMENTS = {
  "openpilot/system/updated/updated.py": [
    [
      "import subprocess\n",
      "import subprocess\nimport selectors\nimport time\n"
    ],
    [
      "def run(cmd: list[str], cwd: str | None = None) -> str:\n  return subprocess.check_output(cmd, cwd=cwd, stderr=subprocess.STDOUT, encoding='utf8')\n",
      "def run(cmd: list[str], cwd: str | None = None, *, timeout: float | None = None,\n        progress=None) -> str:\n  # Bound Git and explicit network operations only. Do not interrupt AGNOS\n  # flashing, mounting, or the existing filesystem consistency operations.\n  if timeout is None and cmd[0] != \"git\":\n    return subprocess.check_output(cmd, cwd=cwd, stderr=subprocess.STDOUT, encoding='utf8')\n  timeout = 300 if timeout is None else timeout\n  env = os.environ.copy()\n  env[\"GIT_TERMINAL_PROMPT\"] = \"0\"\n  env[\"LC_ALL\"] = \"C\"\n  if cmd[0] == \"git\":\n    cmd = [\"git\", \"-c\", \"http.lowSpeedLimit=1024\", \"-c\", \"http.lowSpeedTime=90\", *cmd[1:]]\n  output = bytearray()\n  pending = b\"\"\n  deadline = time.monotonic() + timeout\n  proc = subprocess.Popen(cmd, cwd=cwd, env=env, stdin=subprocess.DEVNULL,\n                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, start_new_session=True)\n  try:\n    with selectors.DefaultSelector() as selector:\n      selector.register(proc.stdout, selectors.EVENT_READ)\n      while True:\n        remaining = deadline - time.monotonic()\n        if remaining <= 0:\n          raise TimeoutError(f\"Update command timed out after {timeout:g}s: {' '.join(cmd)}\")\n        if not selector.select(min(remaining, 1.0)):\n          continue\n        chunk = os.read(proc.stdout.fileno(), 8192)\n        if not chunk:\n          break\n        output.extend(chunk)\n        if progress is not None:\n          lines = re.split(rb\"[\\r\\n]\", pending + chunk)\n          pending = lines.pop()\n          for line in lines:\n            progress(line.decode(\"utf-8\", errors=\"replace\"))\n    if progress is not None and pending:\n      progress(pending.decode(\"utf-8\", errors=\"replace\"))\n    remaining = deadline - time.monotonic()\n    if remaining <= 0:\n      raise TimeoutError(f\"Update command timed out after {timeout:g}s: {' '.join(cmd)}\")\n    try:\n      rc = proc.wait(timeout=remaining)\n    except subprocess.TimeoutExpired as exc:\n      raise TimeoutError(f\"Update command timed out after {timeout:g}s: {' '.join(cmd)}\") from exc\n  except BaseException:\n    # A Git child (remote helper, index-pack, LFS) can retain the pipe even\n    # after its parent exits. Terminate only this subprocess group.\n    try:\n      os.killpg(proc.pid, signal.SIGKILL)\n    except ProcessLookupError:\n      pass\n    proc.wait()\n    raise\n  finally:\n    proc.stdout.close()\n  result = output.decode(\"utf-8\", errors=\"replace\")\n  if rc:\n    raise subprocess.CalledProcessError(rc, cmd, output=result)\n  return result\n"
    ],
    [
      "    git_fetch_output = run([\"git\", \"fetch\", \"origin\", branch], OVERLAY_MERGED)",
      "    last_status = \"\"\n    def report_fetch(line: str) -> None:\n      nonlocal last_status\n      match = re.search(r\"(Receiving objects|Resolving deltas):\\s*(\\d+)%\", line)\n      if match:\n        phase = \"downloading\" if match[1] == \"Receiving objects\" else \"resolving\"\n        status = f\"{phase}... {match[2]}%\"\n        if status != last_status:\n          self.params.put(\"UpdaterState\", status, block=True)\n          last_status = status\n\n    self.params.put(\"UpdaterState\", \"downloading git...\", block=True)\n    git_fetch_output = run([\"git\", \"fetch\", \"--progress\", \"origin\", branch], OVERLAY_MERGED,\n                           timeout=1800, progress=report_fetch)"
    ],
    [
      "    r = [run(cmd, OVERLAY_MERGED) for cmd in cmds]",
      "    r = []\n    for cmd in cmds:\n      submodule = cmd[1] == \"submodule\"\n      self.params.put(\"UpdaterState\", \"updating submodules...\" if submodule else \"checking out...\", block=True)\n      r.append(run(cmd, OVERLAY_MERGED, timeout=1800 if submodule else 300))"
    ],
    [
      "      run([lfs, \"pull\"] if os.path.isfile(lfs) else [\"git\", \"lfs\", \"pull\"], OVERLAY_MERGED)",
      "      self.params.put(\"UpdaterState\", \"downloading models...\", block=True)\n      run([lfs, \"pull\"] if os.path.isfile(lfs) else [\"git\", \"lfs\", \"pull\"], OVERLAY_MERGED, timeout=1800)"
    ],
    [
      "    if AGNOS:\n      handle_agnos_update()",
      "    if AGNOS:\n      self.params.put(\"UpdaterState\", \"checking OS update...\", block=True)\n      handle_agnos_update()"
    ],
    [
      "        exception = f\"command failed: {e.cmd}\\n{e.output}\"",
      "        exception = f\"command failed: {e.cmd}\\n{(e.output or '')[-4000:]}\""
    ]
  ],
  "openpilot/selfdrive/ui/mici/layouts/settings/software.py": [
    [
      "from openpilot.selfdrive.ui.mici.widgets.dialog import BigDialog\n",
      "from openpilot.selfdrive.ui.mici.widgets.dialog import BigDialog, SettingDescriptionDialog\n"
    ],
    [
      "    if self._state == UpdaterState.WAITING_FOR_UPDATER:\n      self.set_rotate_icon(True)",
      "    # Reopening Settings during an automatic or manually started download\n    # must show the live updater status rather than an idle button.\n    if self._state == UpdaterState.IDLE and updater_state not in (\"\", \"idle\"):\n      self._state = UpdaterState.UPDATER_RESPONDING\n\n    if self._state == UpdaterState.WAITING_FOR_UPDATER:\n      self.set_rotate_icon(True)"
    ],
    [
      "      else:\n        if self.get_value() != updater_state:\n          self.set_value(updater_state)",
      "      else:\n        self.set_enabled(False)\n        self.set_rotate_icon(True)\n        if self.get_value() != updater_state:\n          self.set_value(updater_state)"
    ],
    [
      "class InstallUpdateButton(BigButton):",
      "class UpdateErrorButton(BigButton):\n  def __init__(self):\n    super().__init__(\"update error\", \"view details\", scroll=True)\n    self.set_visible(lambda: ui_state.is_offroad() and\n                     (ui_state.params.get(\"UpdaterState\") or \"\") == \"idle\" and\n                     bool(ui_state.params.get(\"LastUpdateException\")))\n    self.set_click_callback(self._show_error)\n\n  def _show_error(self):\n    error = ui_state.params.get(\"LastUpdateException\") or \"No update error recorded.\"\n    gui_app.push_widget(SettingDescriptionDialog(\"Update failed\", error[-1600:]))\n\n\nclass InstallUpdateButton(BigButton):"
    ],
    [
      "      check_update_btn,\n      InstallUpdateButton(),",
      "      check_update_btn,\n      UpdateErrorButton(),\n      InstallUpdateButton(),"
    ]
  ]
}

def process(root: Path, action: str) -> None:
    outputs = {}
    for name, pairs in REPLACEMENTS.items():
        path = root / name
        source = path.read_text(encoding="utf-8")
        for old, new in pairs:
            expected = new if action == "verify" else old
            if source.count(expected) != 1:
                raise ValueError(f"{name}: expected exactly one {action} anchor: {expected[:100]!r}")
            if action == "apply":
                source = source.replace(old, new, 1)
        ast.parse(source, filename=name)
        outputs[path] = source
    if action == "apply":
        for path, source in outputs.items():
            path.write_text(source, encoding="utf-8")
        process(root, "verify")

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=("stock", "apply", "verify"))
    parser.add_argument("--root", type=Path, required=True)
    args = parser.parse_args()
    process(args.root, args.action)

if __name__ == "__main__":
    main()
