#include "EncryptedContentList.h"
#include "WildcardContentList.h"
#include "config.h"

#define RETURN_SUCCESS 0
#define RETURN_FAILURE -1

#define TEST_CRYPT_BLOCK "HTTP://IMAGES.GOOGLE.COM/TESTE"
#define TEST_CRYPT_ALLOW "HTTP://WWW.TESTE.COM.BR/"
#define TEST_WILD_BLOCK  "HTTP://WWW.NETFILTER.COM.ES/"
#define TEST_WILD_ALLOW  "HTTP://WWW.GOOGLE.COM/TESTE"

int main(int argc, char **argv)
{
    libnfi::EncryptedContentList crypt_list;
    crypt_list.read(TESTS_DATA_DIR "/simple_list.key");
    if (!crypt_list.find(TEST_CRYPT_BLOCK, sizeof(TEST_CRYPT_BLOCK))
            || crypt_list.find(TEST_CRYPT_ALLOW, sizeof(TEST_CRYPT_ALLOW)))
        return RETURN_FAILURE;

    libnfi::WildcardContentList wild_list;
    wild_list.read(TESTS_DATA_DIR "/simple_blacklist.txt");
    if (!wild_list.find(TEST_WILD_BLOCK, sizeof(TEST_WILD_BLOCK))
            || wild_list.find(TEST_WILD_ALLOW, sizeof(TEST_WILD_ALLOW)))
        return RETURN_FAILURE;

    return RETURN_SUCCESS;
}
