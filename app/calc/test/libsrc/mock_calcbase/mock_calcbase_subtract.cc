#include <testfw.h>
#include <mock_calcbase.h>

MOCK_WEAK_IMPL(int, calcbase_subtract, int a, int b, int *result)
{
    int mock_ret = 0;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_calcbase); mock_call)
    {
        mock_ret = mock_call->calcbase_subtract(a, b, result);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > %s %d, %d, 0x%p", __func__, a, b, (void *)result);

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
