import {
    EditorState,
    EditorView,
    keymap,
    defaultKeymap,
    indentWithTab,
    StreamLanguage,
    HighlightStyle,
    syntaxHighlighting,
    tags,
    history,
    historyKeymap,
    closeBrackets,
    closeBracketsKeymap
} from "./libraries/code-mirror-6.local.js";
import { Runner } from "./runner.js";

const state = {
    files: [
        {
            content: "variable greetings: string := \"Hello world\";\necho greetings;",
            name: "index.enot",
        }
    ],
    runtimeArguments: [],
    openedFileIndex: 0,
}

const runner = new Runner();

const openArgumentsModal = document.getElementById(
    'open-arguments-modal'
)
const runButton = document.getElementById('run')

const caretLine = document.getElementById('caret-line')
const caretColumn = document.getElementById('caret-column')

const terminal = document.getElementById('terminal')
const exitCode = document.getElementById('exit-code')

const argumentsModal = document.getElementById('arguments-modal');
const closeArgumentsModal = document.getElementById('close-arguments-modal')
const runtimeArgumentsInput = document.getElementById(
    'runtime-arguments'
)

openArgumentsModal.addEventListener('click', () => {
    argumentsModal.showModal();
})

closeArgumentsModal.addEventListener('click', () => {
    argumentsModal.close();
})

runButton.addEventListener('click', async () => {
    terminal.value = ""
    
    exitCode.innerText = await runner.run(
        state.files[state.openedFileIndex],
        [
            state.files[state.openedFileIndex].name,
            ...state.runtimeArguments
        ]
    )
})

const descriptor = Object.getOwnPropertyDescriptor(
    HTMLTextAreaElement.prototype,
    'value'
)
Object.defineProperty(terminal, 'value', {
    get() {
        return descriptor.get.call(this)
    },
    set(value) {
        descriptor.set.call(this, value)

        terminal.scrollTo({
            top: terminal.scrollHeight
        })
    }
})

document.getElementById('stwitch-output').addEventListener('click', () => {
    document.getElementById('output-window').classList.toggle('editor__window--closed')
})

runtimeArgumentsInput.addEventListener('input', (event) => {
    state.runtimeArguments = []
    if (event.target.value) {
        state.runtimeArguments = event.target.value.split(" ");
    }
})

const enotLanguage = StreamLanguage.define({
    token(stream) {
        const matches = [
            {
                regexp: /\/\/.*/,
                type: "comment"
            },
            {
                regexp: /"[^"]*"/,
                type: "string"
            },
            {
                regexp: /\b(echo|if|else|while|for|repeat|break|continue|to|trust)\b/,
                type: "controlKeyword"
            },
            {
                regexp: /\b(variable|constant|named)\b/,
                type: "definitionKeyword"
            },
            {
                regexp: /\b(number|string|boolean)\b/,
                type: "typeName"
            },
            {
                regexp: /\b(true|false)\b/,
                type: "bool"
            },
            {
                regexp: /\b\d+\b/,
                type: "number"
            },
            {
                regexp: /\b(is)\b/,
                type: "operatorKeyword"
            },
            {
                regexp: /\b(and|or|not)\b/,
                type: "operatorKeyword"
            }
        ];

        if (stream.eatSpace()) {
            return null
        }

        for (const match of matches) {
            if (stream.match(match.regexp)) {
                return match.type;
            }
        }

        stream.next()
        return null
    }
});

const vsCodeHighlight = HighlightStyle.define([
    { tag: tags.comment, color: "#6a9955", fontStyle: "italic" },
    { tag: tags.string, color: "#ce9178" },
    { tag: tags.controlKeyword, color: "#c586c0" },
    { tag: tags.definitionKeyword, color: "#569cd6" },
    { tag: tags.typeName, color: "#4ec9b0" },
    { tag: tags.bool, color: "#569cd6" },
    { tag: tags.number, color: "#b5cea8" },
    { tag: tags.operatorKeyword, color: "#569cd6" }
]);

const editorTheme = EditorView.theme({
    "&": {
        height: "100%"
    },
    "&.cm-focused": {
        outline: "none"
    },
    ".cm-scroller": {
        overflow: "auto"
    },
    ".cm-content": {
        caretColor: "#ffffff",
        whiteSpace: "pre-wrap",
        wordBreak: "break-word",
        maxWidth: "100%"
    },
    ".cm-cursor, .cm-dropCursor": {
        borderLeftColor: "#ffffff",
        borderLeftWidth: "2px"
    },
    ".cm-line": {
        whiteSpace: "pre-wrap",
        wordBreak: "break-word"
    }
});


const editorUpdateListeners = [
    (update) => {
        state.files[state.openedFileIndex].content = 
            update.state.doc.toString();
    },
    (update) => {
        const state = update.state;
        const cursorOffset = state.selection.main.head;
        const line = state.doc.lineAt(cursorOffset);

        caretLine.textContent = Math.round(line.number * 10) / 10;
        caretColumn.textContent = Math.round(
            (cursorOffset - line.from + 1) * 10
        ) / 10;
    }
]

const callEditorUpdateListenerIf = (condition, argument) => {
    for (const updateListener of editorUpdateListeners) {
        if (condition) {
            updateListener(argument)
        }
    }
}

new EditorView({
    state: EditorState.create({
        doc: state.files[state.openedFileIndex].content,
        extensions: [
            enotLanguage,
            editorTheme,
            syntaxHighlighting(vsCodeHighlight),
            closeBrackets(),
            history(),
            keymap.of([
                ...closeBracketsKeymap,
                ...historyKeymap,
                ...defaultKeymap,
                indentWithTab,
                EditorView.lineWrapping
            ]),
            EditorView.updateListener.of((update) => {
                callEditorUpdateListenerIf(update.docChanged, update);
                callEditorUpdateListenerIf(
                    update.docChanged || update.selectionSet,
                    update
                );
            })
        ]
    }),
    parent: document.getElementById('source')
});

runner.addOutputListener((text) => {
    text = text.replace(/[\u001b\u009b][[()#;?]*(?:[0-9]{1,4}(?:;[0-9]{0,4})*)?[0-9A-ORZcf-nqry=><]/g, '');
    terminal.value = terminal.value + text + "\n"
})

