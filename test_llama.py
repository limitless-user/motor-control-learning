import ollama

# Test: Can we talk to Llama?
response = ollama.generate(
    model="artifish/llama3.2-uncensored",  # Your model name
    prompt="What is 2+2?"
)

print(response["response"])