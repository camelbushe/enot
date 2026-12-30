import createModule from "../scripts/runtime/enot-runtime.js"

export class Runner {
    #runtimeModule;
    #outputListeners = [];

    #callOutputListeners(argument) {
        for (const listener of this.#outputListeners) {
            listener(argument);
        }
    }

    addOutputListener(listener) {
        this.#outputListeners.push(listener);
    }

    async run(file, args = []) {
        this.#runtimeModule = await createModule({
            print: (text) => {
                this.#callOutputListeners(text);
            },
            printErr: (text) => {
                this.#callOutputListeners(text)
            },
        })

        this.#runtimeModule.FS.writeFile(
            file.name,
            file.content
        );

        try {
            return this.#runtimeModule.callMain(args);
        } catch (error) {
            if (error instanceof WebAssembly.Exception) {
                this.#callOutputListeners(
                    this.#runtimeModule.getExceptionMessage(error)[1]
                );
            } else {
                this.#callOutputListeners("Unknown internal error");
            }
            
            return 1;
        }
    }

    get runtimeModule() {
        return this.#runtimeModule;
    }
}