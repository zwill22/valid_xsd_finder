#include "xsd.h"

#include <stdio.h>
#include <string.h>

#include <libxml/parser.h>
#include <libxml/xmlschemas.h>
#include <libxml/xmlschemastypes.h>

void printSchemaError(const char* formattedMessage) {
    fprintf(stderr, "Schema Error: %s", formattedMessage);
}

void printSchemaWarning(const char* formattedMessage) {
    fprintf(stderr, "Schema Warning: %s", formattedMessage);
}

void schemaErrorHandlerAdapter(void *ctx, const char *msg, ...) {
    char buffer[1024];
    va_list args;

    // Use vsnprintf to format the variadic arguments into a buffer
    va_start(args, msg);
    vsnprintf(buffer, sizeof(buffer), msg, args);
    va_end(args);

    // Call our simple, non-variadic function
    printSchemaError(buffer);
}

void schemaWarningHandlerAdapter(void *ctx, const char *msg, ...) {
    char buffer[1024];
    va_list args;

    // Use vsnprintf to format the variadic arguments into a buffer
    va_start(args, msg);
    vsnprintf(buffer, sizeof(buffer), msg, args);
    va_end(args);

    // Call our simple, non-variadic function
    printSchemaWarning(buffer);
}

int validateXSDSchema(const char *schemaFile) {
    xmlSchemaParserCtxtPtr parserCtxt = NULL;
    xmlSchemaPtr schema = NULL;
    int result = 0;

    // Initialize libxml2
    xmlInitParser();
    LIBXML_TEST_VERSION;

    // Create schema parser context
    parserCtxt = xmlSchemaNewParserCtxt(schemaFile);
    if (parserCtxt == NULL) {
        fprintf(stderr, "Failed to create schema parser context\n");
        result = -1;
        goto cleanup;
    }

    // Parse the schema
    schema = xmlSchemaParse(parserCtxt);
    if (schema == NULL) {
        result = -1;
        goto cleanup;
    }
    result = 0;

cleanup:
    // Clean up
    if (schema != NULL) {
        xmlSchemaFree(schema);
    }
    if (parserCtxt != NULL) {
        xmlSchemaFreeParserCtxt(parserCtxt);
    }

    // Cleanup libxml2
    xmlSchemaCleanupTypes();
    xmlCleanupParser();
    xmlMemoryDump();

    return result;
}

int validate(const char *file) {
    const int result = validateXSDSchema(file);

    if (result == 0) {
        return 0;
    }
    return 1;
}
