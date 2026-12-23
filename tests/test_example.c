// Пример теста. Для своей фичи создайте tests/test_<фича>.c, CMakeLists.txt менять не нужно.
// Тест пройден, если main вернул 0.
// После добавления файла сначала запустите конфигурацию CMake (она есть в run.bat), затем сборку.
// Запуск всех тестов: ctest --test-dir build -C Release --output-on-failure
#include <TCC/TCC_money.h>
#include "TCC_test.h"

static int testYearSum(void)
{
    const TCC_Date date1999 = {.day = 31, .month = 12, .year = 1999};
    const TCC_Date date2000 = {.day = 1, .month = 1, .year = 2000};
    TCC_MoneyNotes* notes;
    TCC_TEST_CHECK(TCC_moneyNotesCreate(&notes, 3) == TCC_ERROR_MISSING);
    TCC_moneyNotesInsert(notes, 500, date1999);
    TCC_moneyNotesInsert(notes, 1000, date2000);
    TCC_moneyNotesInsert(notes, 2000, date2000);

    const TCC_Money sum1999 = TCC_moneyYearSum(notes, 1999);
    const TCC_Money sum2000 = TCC_moneyYearSum(notes, 2000);
    const TCC_Money sum2001 = TCC_moneyYearSum(notes, 2001);
    TCC_moneyNotesDel(&notes);

    TCC_TEST_CHECK(sum1999 == 500);
    TCC_TEST_CHECK(sum2000 == 3000);
    TCC_TEST_CHECK(sum2001 == 0);
    return 0;
}

int main(void)
{
    return testYearSum();
}
