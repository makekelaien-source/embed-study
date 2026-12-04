import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import study_book


class LessonMakeCleanupTests(unittest.TestCase):
    def test_day_make_rules_are_lesson_sources(self):
        for name in ['03-code_codex/D26-make-basics/lesson.mk',
                     '03-code_codex/D26-regression-make/D26-check.mk',
                     '04-notes/D27-build.mk']:
            with self.subTest(name=name):
                study_book.check_cleanup_path(name)

    def test_day_named_collision_fixture_is_supported(self):
        study_book.check_cleanup_path('03-code_codex/D26-regression-make/normal-demo/check')

    def test_unrelated_and_protected_files_remain_rejected(self):
        for name in ['03-code_codex/shared-command/build.mk',
                     '03-code_codex/shared-command/check',
                     '03-code_codex/study-books/check',
                     '05-projects/realtime-terminal/D26-check.mk',
                     '00-memory/D26-check.mk',
                     '03-code_codex/D26-regression-make/program.exe']:
            with self.subTest(name=name):
                with self.assertRaises(ValueError):
                    study_book.check_cleanup_path(name)


if __name__ == '__main__':
    unittest.main()
