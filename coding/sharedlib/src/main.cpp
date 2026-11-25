#include <lib/base/base.h>
#include <lib/coding/_kaba_export.h>
#include <lib/kaba/kaba.h>

extern "C" {
__attribute__ ((visibility ("default")))
void export_symbols(kaba::IExporter* e) {
	kaba::make_context_public(e); // work-around until we can purely use kapi

	export_package_coding(e);
}
}

// required for linking the shared library!
namespace os::app {
int main(const Array<string>&) {
	return 0;
}
}

