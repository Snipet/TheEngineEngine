# Checking the chat's summary of a long conversation (for the owner)

(This works once the chat's compaction, commit 9ceea03, is in the app you run. The lead says when.)

The chat in the app now summarizes a long conversation, so that it can go on without growing without end. Normally
that happens only after a long session, some 25 to 40 working turns. This page sets it to happen within a few turns,
so you can see it work once and tell us what the service did. Nobody on our side can call the API, so yours is the
first real run.

## Setting it low

Start the app from a Terminal, with the variable `TEE_CHAT_COMPACT_AT` set to a number of tokens in front of the
command that runs it. For an app you built:

```sh
TEE_CHAT_COMPACT_AT=30000 ./build-dev/bin/TheEngineEngine
```

- 30000 is the smallest the app accepts. A smaller number is raised to it, so the summary cannot come every turn.
- Starting the app from the Finder, the Dock, or with `open`, does not pass the variable on.
- The app reads it once, when it starts. Without it, the summary comes at 200,000 tokens, as usual.

## What to do, and what you should see

1. Open the chat and tell Claude one fact it could not know otherwise, early. For example: "Remember: my target is
   300 kW at 7000 rpm."
2. Then work as usual for a few turns, with tool use: read sections of the build, list the builds, run a dyno sweep
   or a predicted curve. Each turn with tools adds some 5,000 to 8,000 tokens.
3. When the summary happens, you see two dim lines before your next message's answer:
   - "Summarizing the earlier conversation to make room..."
   - "The earlier conversation was summarized."

   The first can stay for some seconds while the summary is written.
4. Then ask: "What is my target?" Claude should still know the 300 kW at 7000 rpm, from the summary.
5. Send one or two more messages, to see that the chat goes on after the summary.

Everything you saw stays on the screen. Only what is sent to Claude is shortened.

## If it does not work, send us

- **A dim line "The earlier conversation could not be summarized (the API: ...); it goes on in full."** Send that
  line's words. They are the service's own reason: a status, an error type and code, and the start of its message.
  They contain no key. The chat then goes on with the whole conversation, as before.
- **A notice after the summary, on your next message, that says "the API answered 400: ..."**, or any other error
  there. Send its words. Two things nobody here could check would show up here: whether the service takes the
  summary together with the app's fallback setting, and whether it takes the app's caching setting on the summary
  request. If this happens, New chat starts afresh.
- **Claude not knowing the early fact after the summary.** Send what you asked and what it answered.

Never send your key: no line the chat shows contains it.
