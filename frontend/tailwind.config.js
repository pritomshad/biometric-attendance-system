/** @type {import('tailwindcss').Config} */
export default {
  content: [
    "./index.html",
    "./src/**/*.{js,ts,jsx,tsx}",
  ],
  theme: {
    extend: {
      colors: {
        forest: {
          50: '#f2fcf5',
          100: '#e1f8e8',
          200: '#c3eed2',
          300: '#94deb3',
          400: '#5cc58f',
          500: '#36a672',
          600: '#268559',
          700: '#206a49',
          800: '#1d543c',
          900: '#194533',
          950: '#0d271d',
        }
      }
    },
  },
  plugins: [],
}
