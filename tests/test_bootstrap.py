import pathlib
import unittest
ROOT = pathlib.Path(__file__).resolve().parents[1]
class BootstrapTests(unittest.TestCase):
    def test_project_contract(self):
        for term in ('NS2xUSBDirect.nro', 'SD-only', 'unverified'):
            self.assertIn(term, (ROOT / 'README.md').read_text())
    def test_dependency_gate(self):
        audit = (ROOT / 'docs/upstream.md').read_text()
        self.assertIn('No third-party code imported', audit)
        self.assertIn('Excluded', audit)
if __name__ == '__main__':
    unittest.main()
