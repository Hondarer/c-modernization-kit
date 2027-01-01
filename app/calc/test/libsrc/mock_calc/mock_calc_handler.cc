#include <testfw.h>
#include <mock_calc.h>

MOCK_WEAK_IMPL(int, calc_handler, calc_kind kind, int a, int b, int *result)
{
    int mock_ret = 0;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_calc); mock_call)
    {
        mock_ret = mock_call->calc_handler(kind, a, b, result);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > %s %d, %d, %d, 0x%p", __func__, static_cast<int>(kind), a, b, (void *)result);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" -> %d, %d\n", *result, mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}
