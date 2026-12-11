"""Exercise the isolated subprocess helper without importing openpilot."""
import os
import re
import selectors
import signal
import subprocess
import sys
import time
import unittest

from patch_updater import REPLACEMENTS

UPDATER = "openpilot/system/updated/updated.py"

class UpdaterTests(unittest.TestCase):
    def setUp(self):
        helper = REPLACEMENTS[UPDATER][1][1]
        namespace = dict(os=os, re=re, selectors=selectors, signal=signal,
                         subprocess=subprocess, time=time)
        exec(compile(helper, UPDATER, "exec"), namespace)
        self.run_command = namespace["run"]

    def test_success_and_progress(self):
        progress = []
        output = self.run_command(
            [sys.executable, "-c", "import sys; sys.stdout.write('Receiving objects: 42%\\rDone\\n'); sys.stdout.flush()"],
            timeout=5, progress=progress.append)
        self.assertIn("Done", output)
        self.assertEqual(progress, ["Receiving objects: 42%", "Done"])

    def test_timeout(self):
        start = time.monotonic()
        with self.assertRaisesRegex(TimeoutError, "timed out"):
            self.run_command([sys.executable, "-c", "import time; time.sleep(30)"], timeout=0.2)
        self.assertLess(time.monotonic() - start, 3)

    def test_failure_preserves_output(self):
        with self.assertRaises(subprocess.CalledProcessError) as caught:
            self.run_command([sys.executable, "-c", "print('network failure'); raise SystemExit(2)"], timeout=5)
        self.assertEqual(caught.exception.returncode, 2)
        self.assertIn("network failure", caught.exception.output)

    def test_timeout_with_child_holding_pipe(self):
        code = "import subprocess, sys; subprocess.Popen([sys.executable, '-c', 'import time; time.sleep(30)'])"
        with self.assertRaises(TimeoutError):
            self.run_command([sys.executable, "-c", code], timeout=0.3)
