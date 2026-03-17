#include <stdio.h>
#include <string.h>
#include <emscripten/emscripten.h>
#include <emscripten/fetch.h>

/* ─── GET 回呼 ─────────────────────────────────────────── */

void on_get_success(emscripten_fetch_t *fetch)
{
    printf("[GET] 狀態碼: %d\n", fetch->status);
    printf("[GET] 收到 %llu bytes\n", fetch->numBytes);

    /* 印出前 512 個字元（避免輸出爆版） */
    int print_len = fetch->numBytes < 512 ? (int)fetch->numBytes : 512;
    printf("[GET] 回應內容 (前 %d bytes):\n%.*s\n",
           print_len, print_len, fetch->data);

    emscripten_fetch_close(fetch);
}

void on_get_error(emscripten_fetch_t *fetch)
{
    printf("[GET] 請求失敗，狀態碼: %d  URL: %s\n",
           fetch->status, fetch->url);
    emscripten_fetch_close(fetch);
}

/* ─── POST 回呼 ────────────────────────────────────────── */

void on_post_success(emscripten_fetch_t *fetch)
{
    printf("[POST] 狀態碼: %d\n", fetch->status);
    printf("[POST] 收到 %llu bytes\n", fetch->numBytes);

    int print_len = fetch->numBytes < 512 ? (int)fetch->numBytes : 512;
    printf("[POST] 回應內容 (前 %d bytes):\n%.*s\n",
           print_len, print_len, fetch->data);

    emscripten_fetch_close(fetch);
}

void on_post_error(emscripten_fetch_t *fetch)
{
    printf("[POST] 請求失敗，狀態碼: %d\n", fetch->status);
    emscripten_fetch_close(fetch);
}

/* ─── 發送 GET 請求 ─────────────────────────────────────── */

void do_get_request(void)
{
    emscripten_fetch_attr_t attr;
    emscripten_fetch_attr_init(&attr);

    strcpy(attr.requestMethod, "GET");
    attr.attributes = EMSCRIPTEN_FETCH_LOAD_TO_MEMORY;
    attr.onsuccess  = on_get_success;
    attr.onerror    = on_get_error;

    /* 使用 httpbin.org 測試端點（公開 JSON 回應）*/
    emscripten_fetch(&attr, "https://httpbin.org/get");
    printf("[GET] 請求已送出：https://httpbin.org/get\n");
}

/* ─── 發送 POST 請求 ────────────────────────────────────── */

void do_post_request(void)
{
    emscripten_fetch_attr_t attr;
    emscripten_fetch_attr_init(&attr);

    strcpy(attr.requestMethod, "POST");
    attr.attributes = EMSCRIPTEN_FETCH_LOAD_TO_MEMORY;
    attr.onsuccess  = on_post_success;
    attr.onerror    = on_post_error;

    /* 設定 Content-Type header */
    const char *headers[] = {
        "Content-Type", "application/json",
        NULL  /* 陣列必須以 NULL 結尾 */
    };
    attr.requestHeaders = headers;

    /* POST body */
    const char *body = "{\"hello\": \"emscripten\", \"value\": 42}";
    attr.requestData     = body;
    attr.requestDataSize = strlen(body);

    emscripten_fetch(&attr, "https://httpbin.org/post");
    printf("[POST] 請求已送出：https://httpbin.org/post\n");
}

/* ─── 入口點 ────────────────────────────────────────────── */

int main(void)
{
    printf("=== Emscripten Fetch Demo ===\n");

    do_get_request();
    do_post_request();

    /*
     * fetch 是非同步的；main() 結束後 Emscripten 的事件迴圈
     * 會繼續執行，等回呼被觸發後印出結果。
     */
    return 0;
}
